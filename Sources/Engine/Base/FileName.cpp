/* Copyright (c) 2002-2012 Croteam Ltd.
   Copyright (c) 2023-2026 Dreamy Cecil
This program is free software; you can redistribute it and/or modify
it under the terms of version 2 of the GNU General Public License as published by
the Free Software Foundation


This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program; if not, write to the Free Software Foundation, Inc.,
51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA. */

#include "StdH.h"

#include <Engine/Base/FileName.h>

#include <list>
#include <vector>

// [Cecil] Check if there's a path separator character at some position
bool CTString::PathSeparatorAt(size_t i) const {
  return str_String[i] == '/' || str_String[i] == '\\';
};

// [Cecil] Remove directory from the filename
CTString CTString::NoDir(void) const {
  return Substr(FindLastOf("/\\") + 1);
};

// [Cecil] Remove extension from the filename
CTString CTString::NoExt(void) const {
  const size_t iPeriodPos(RFind('.'));
  const size_t iLastDir(FindLastOf("/\\"));

  // No period found or it's before the last directory
  if (iPeriodPos == npos || (iLastDir != npos && iPeriodPos < iLastDir)) {
    return *this;
  }

  return Substr(0, iPeriodPos);
};

// [Cecil] Get name of the file
CTString CTString::FileName(void) const {
  return NoDir().NoExt();
};

// [Cecil] Get path to the file
CTString CTString::FileDir(void) const {
  const size_t iLastDirectory(FindLastOf("/\\") + 1);
  return Substr(0, iLastDirectory);
};

// [Cecil] Get file extension with the period
CTString CTString::FileExt(void) const {
  const size_t iPeriodPos(RFind('.'));
  const size_t iLastDir(FindLastOf("/\\"));

  // No period found or it's before the last directory
  if (iPeriodPos == npos || (iLastDir != npos && iPeriodPos < iLastDir)) {
    return "";
  }

  return Substr(iPeriodPos);
};

// [Cecil] Go up the path until a certain directory
size_t CTString::GoUpUntilDir(CTString strDirName) const {
  // Convert every string in the same case
  CTString strPath(*this);
  strPath.ToLower();
  strDirName.ToLower();

  // Make consistent slashes
  strPath.ReplaceChar('\\', '/'); // [Cecil] NOTE: Internally for GoUpUntilDir()

  // Absolute path, e.g. "abc/strDirName/qwe"
  size_t iDir(strPath.RFind("/" + strDirName + "/"));
  if (iDir != npos) return iDir + 1;

  // Relative down to the desired directory, e.g. "abc/qwe/strDirName"
  iDir = strPath.RFind("/" + strDirName) + 1;
  if (iDir == strPath.Length() - strDirName.Length()) return iDir;

  // Relative up to the desired directory, e.g. "strDirName/abc/qwe"
  iDir = strPath.Find(strDirName + "/");
  if (iDir == 0) return 0;

  // No extra directories up or down the path, must be the same
  if (strPath == strDirName) {
    return 0;
  }

  return npos;
};

// [Cecil] Normalize the path taking "backward" and "current" directories into consideration
// E.g. "abc\\sub1\\../sub2/./qwe" -> "abc\\sub2\\qwe"
void CTString::NormalizePath(void) {
  const size_t ctOriginalLength = Length();
  ReplaceChar('/', '\\');

  // Gather parts of the entire path
  std::list<CTString> aParts;
  CharSplit('\\', aParts);

  std::vector<const CTString *> aFinalPathParts;
  aFinalPathParts.reserve(aParts.size());

  // Iterate through the list of directories
  for (const CTString &strPart : aParts) {
    // Ignore current directories
    if (strPart == ".") continue;

    // If encountered a "backward" directory and there are some directories written
    // AND it's not another "backward" directory (that has been written because it can't go up any more)
    if (strPart == ".." && !aFinalPathParts.empty() && *aFinalPathParts.back() != "..") {
      // Remove the last directory (go up one directory) and skip to the next one
      aFinalPathParts.pop_back();
      continue;
    }

    // Add directory to the final path
    aFinalPathParts.push_back(&strPart);
  }

  // Reset current path
  Fill(ctOriginalLength, '\0');

  // Compose the final path
  for (const CTString *pstrPart : aFinalPathParts) {
    // Add separators between the directories
    if (pstrPart != aFinalPathParts.front()) *this += "\\";

    *this += *pstrPart;
  }
};

// [Cecil] Get length of the root name, if there's any
size_t CTString::RootNameLength() const {
#if SE1_WIN
  const size_t ctLen = Length();

  // Starts with a drive letter and a colon (e.g. "C:" - Windows drive)
  if (ctLen >= 2) {
    const char chUpper = (char)toupper(static_cast<UBYTE>(str_String[0]));

    if (chUpper >= 'A' && chUpper <= 'Z' && str_String[1] == ':') {
      return 2;
    }
  }

  // Starts with a double separator and has any directory right after (e.g. "//server/abc" - UNC path)
  if (ctLen > 2 && PathSeparatorAt(0) && PathSeparatorAt(1) && !PathSeparatorAt(2)) {
    size_t i = 2;

    // Skip server name
    while (i < ctLen && !PathSeparatorAt(i)) {
      ++i;
    }

    // No shared resource separator found
    if (i == ctLen) return ctLen;

    // Skip separator and search for the next one after the shared resource name
    do {
      ++i;
    } while (i < ctLen && !PathSeparatorAt(i));

    return i;
  }
#endif

  // If not a relative path, this may be valid on Linux as the root directory is just "/" (i.e. no preceeding "root name")
  return 0;
};

// [Cecil] Reworked to remove absolute path to the game or mod resources, leaving relative paths alone
// and throwing if the absolute path is outside the directory with game/mod resources
void CTString::RemoveApplicationPath_t(void) {
  // Already relative
  if (IsRelative()) return;

  bool bRemoved = false;

  // [Cecil] Try removing path to the mod resources first
  if (_fnmMod != "") {
    bRemoved = RemovePrefix(ExpandPath::ModDir());
  }

  // [Cecil] Try removing path to the game resources
  if (!bRemoved) {
    bRemoved = RemovePrefix(ExpandPath::GameDir());
  }

  // Failed to remove anything, meaning that the path is outside the game directory
  if (!bRemoved) ThrowF_t(TRANS("\"%s\" path is outside the root game directory"), ConstData());
};

// [Cecil] Convert from a relative path to an absolute path and add missing backslashes
// Returns TRUE if the path becomes absolute as a result
BOOL CTString::SetFullDirectory(void) {
  CTString &str = *this;
  INDEX iLength = str.Length();

  // Add missing backslash at the end
  if (iLength > 0 && !str.PathSeparatorAt(iLength - 1)) {
    str += "\\";
  }

  // Convert relative path into absolute path
  bool bAbsolute = IsAbsolute();
  extern CTFileName _fnmInternalAppPath;

  if (!bAbsolute && _fnmInternalAppPath != "") {
    str = _fnmInternalAppPath + str;
    bAbsolute = TRUE;
  }

  // Normalize the rest of the path (leave relative path as is)
  if (bAbsolute) str.NormalizePath();

  return bAbsolute;
};

// [Cecil] Read string as a filename from a stream
void CTStream::ReadFileName(CTString &fnmFileName)
{
  // if dictionary is enabled
  if (strm_dmDictionaryMode == CTStream::DM_ENABLED) {
    // read the index in dictionary
    INDEX iFileName;
    *this >> iFileName;
    // get that file from the dictionary
    fnmFileName = strm_afnmDictionary[iFileName];

  // if dictionary is processing or not active
  } else {
    char strTag[] = "_FNM"; strTag[0] = 'D';  // must create tag at run-time!
    // skip dependency catcher header
    ExpectID_t(strTag);

    // read the string
    *this >> fnmFileName;
  }
};

// [Cecil] Write string as a filename into a stream
void CTStream::WriteFileName(const CTString &fnmFileName)
{
  // if dictionary is enabled
  if (strm_dmDictionaryMode == CTStream::DM_ENABLED) {
    // try to find the filename in dictionary
    CTString *pfnmExisting = strm_ntDictionary.Find(fnmFileName);
    // if not existing
    if (pfnmExisting==NULL) {
      // add it
      pfnmExisting = &strm_afnmDictionary.Push();
      *pfnmExisting = fnmFileName;
      strm_ntDictionary.Add(pfnmExisting);
    }
    // write its index
    *this << strm_afnmDictionary.Index(pfnmExisting);

  // if dictionary is processing or not active
  } else {
    char strTag[] = "_FNM"; strTag[0] = 'D';  // must create tag at run-time!
    // write dependency catcher header
    WriteID_t(strTag);

    // write the string
    *this << fnmFileName;
  }
};
