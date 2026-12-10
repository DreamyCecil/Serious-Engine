/* Copyright (c) 2002-2012 Croteam Ltd. 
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


#ifndef SE_INCL_STREAM_H
#define SE_INCL_STREAM_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Base/Translation.h>
#include <Engine/Base/Lists.h>
#include <Engine/Base/CTString.h>
#include <Engine/Base/FileName.h>
#include <Engine/Base/ErrorReporting.h>
#include <Engine/Base/Unzip.h>
#include <Engine/Templates/DynamicStackArray.h>
#include <Engine/Templates/DynamicContainer.h>
#include <Engine/Templates/NameTable.h>

#include <array>

// [Cecil] Exception handling for streams only on Windows OS
#if SE1_WIN

#define CTSTREAM_BEGIN CTStream::EnableStreamHandling(); __try
#define CTSTREAM_END __except( CTStream::ExceptionFilter( GetExceptionCode(),\
                                                          GetExceptionInformation()) )\
  {\
     CTStream::ExceptionFatalError();\
  }; CTStream::DisableStreamHandling();

#else
  #define CTSTREAM_BEGIN CTStream::EnableStreamHandling();
  #define CTSTREAM_END   CTStream::DisableStreamHandling();
#endif

// [Cecil] Optimized chunk ID class
class CChunkID {
private:
  ULONG ulID;

public:
  // Default constructor
  constexpr CChunkID() noexcept : ulID(0) {};

  // Construct chunk ID from a 4-character string literal, e.g. CChunkID{"ABCD"} for "ABCD" in a file
  constexpr CChunkID(const char (&strTag)[5]) noexcept :
    ulID(Pack(strTag[0], strTag[1], strTag[2], strTag[3])) {};

  // Construct chunk ID from 4 characters in order, e.g. CChunkID{'A', 'B', 'C', 'D'} for "ABCD" in a file
  constexpr CChunkID(char a, char b, char c, char d) noexcept :
    ulID(Pack(a, b, c, d)) {};

  // Construct chunk ID from an existing ID, e.g. read from a file
  constexpr explicit CChunkID(ULONG ulSetID) noexcept : ulID(ulSetID) {};

  // Retrieve raw chunk ID value as is
  constexpr ULONG GetValue(void) const noexcept { return ulID; };

private:
  // Pack four characters of the chunk ID into a single integer
  static constexpr ULONG Pack(char a, char b, char c, char d) noexcept {
    const ULONG ulA = static_cast<UBYTE>(a);
    const ULONG ulB = static_cast<UBYTE>(b);
    const ULONG ulC = static_cast<UBYTE>(c);
    const ULONG ulD = static_cast<UBYTE>(d);
    return SE1_BYTEORDER_LE ? (ulA | (ulB << 8) | (ulC << 16) | (ulD << 24))
                            : (ulD | (ulC << 8) | (ulB << 16) | (ulA << 24));
  };

  // Get byte shift inside the chunk ID for the specified "character" of the ID based on the endianness
  static constexpr size_t GetCharShift(size_t i) noexcept {
    //ASSERTMSG(i < 4, "Byte shift is too large for CChunkID");
    return (SE1_BYTEORDER_LE ? i : (3 - i));
  };

public:
  // Retrieve specific character of the chunk ID regardless of the endianness, e.g. CChunkID{"ABCD"}[0] == 'A'
  constexpr char operator[](size_t i) const noexcept {
    const ULONG ulShift = ulID >> (8 * GetCharShift(i));
    return static_cast<char>(ulShift & 0xFF);
  };

  // Convert chunk ID into a printable 4-character string
  constexpr std::array<char, 5> ToChars(void) const noexcept {
    return {{ (*this)[0], (*this)[1], (*this)[2], (*this)[3], '\0' }};
  };

  // Comparison
  friend constexpr bool operator==(CChunkID a, CChunkID b) noexcept { return a.ulID == b.ulID; };
  friend constexpr bool operator!=(CChunkID a, CChunkID b) noexcept { return a.ulID != b.ulID; };

  // Serialization
  friend inline CTStream &operator>>(CTStream &istr, CChunkID &t);
  friend inline CTStream &operator<<(CTStream &ostr, CChunkID  t);
};

// [Cecil] Sanity checks
static_assert(sizeof(CChunkID) == 4, "CChunkID must be 4 bytes long");
static_assert(std::is_trivially_copyable<CChunkID>::value, "CChunkID must be copyable");

// [Cecil] Structure that expands a relative path to the absolute path for writing/reading files
struct ENGINE_API ExpandPath {
  CTString fnmExpanded; // Absolute path to the file

  enum EType {
    E_PATH_INVALID = 0,
    E_PATH_ABSOLUTE, // Already an absolute path that can be inside any directory (including other types)
    E_PATH_GAME,     // Path inside any game directory
    E_PATH_MOD,      // Path inside the current mod directory
  };

  EType eType; // Inside which directory this path is
  const IZip::CEntry *pZipEntry; // File from an archive

  __forceinline ExpandPath() : eType(E_PATH_INVALID), pZipEntry(NULL) {};

  // Get a potential substitution for some file
  static bool GetSub(CTString &fnm);

  // Get absolute base path to the directory with game resources
  // Not guaranteed to be the same as the root directory but it must be within it
  static CTString GameDir(void);

  // Get absolute base path to the directory with mod resources
  static CTString ModDir(void);

  // Get full path on disk from any relative/absolute path
  // Relative paths get prepended with the absolute path to the root game directory
  static CTString OnDisk(CTString fnmFile);

  // Expand some path to the directory for temporary files (must be absolute)
  static CTString ToTemp(const CTString &fnmRelative);

  // Expand some path to the directory for personal user data (must be absolute)
  static CTString ToUser(const CTString &fnmRelative, bool bMod = false);

  // Get full path for writing a file on disk
  // Accepted flags: DLI_ONLYMOD/DLI_IGNOREMOD, DLI_IGNORELISTS
  bool ForWriting(const CTString &fnmFile, ULONG ulFlags);

  // Get full path for reading a file from disk or from some archive
  // Accepted flags: DLI_SEARCHGAMES, DLI_ONLYMOD/DLI_IGNOREMOD, DLI_ONLYGRO/DLI_IGNOREGRO
  bool ForReading(const CTString &fnmFile, ULONG ulFlags);

  // Like ForReading() but without any substitutions for non-existing files
  // Accepted flags: DLI_SEARCHGAMES, DLI_ONLYMOD/DLI_IGNOREMOD, DLI_ONLYGRO/DLI_IGNOREGRO
  bool ForReading_internal(const CTString &fnmFile, ULONG ulFlags);

  // Shortcut for getting an absolute path to some resource
  static CTString FindRes(const CTString &fnmFile, bool bIncludeArchives = true);

  // Checks whether the expanded path points to a file inside an archive
  inline bool IsFromArchive(void) const {
    return pZipEntry != NULL;
  };
};

/*
 * CroTeam stream class -- abstract base class
 */
class ENGINE_API CTStream {
public:
  // Modes for opening streams
  enum OpenMode {
    // [Cecil] Removed obsolete OM_READTEXT, OM_WRITETEXT, OM_READBINARY & OM_WRITEBINARY
    // Their values were equal to the following OM_READ and OM_WRITE values anyway
    OM_READ  = 1,
    OM_WRITE = 2,
  };

  // Direction for seeking
  enum SeekDir {
    SD_BEG = SEEK_SET,
    SD_END = SEEK_END,
    SD_CUR = SEEK_CUR,
  };

  enum DictionaryMode {
    DM_NONE,       // No dictionary on this file (yet)
    DM_ENABLED,    // Dictionary is enabled, reading/writing the rest of the file
    DM_PROCESSING, // Reading/writing the dictionary itself
  };

public:
  CListNode strm_lnListNode;  // for linking into main library's list of opened streams
  static const size_t strm_ctMaxSizeForWriting;

public:
  // [Cecil] Reimplementation of the common stream mechanism from the original engine versions (1.00 ~ 1.07; 1.50)
  // that holds and processes data inside a memory buffer, which is currently only used for reading files from archives
  // and for CTMemoryStream, both of which already worked like this, but now this logic is unified.
  // CTFileStream that processes files via fopen() doesn't use this (measured speed showed no current benefits).
  UBYTE *strm_pubBufferBegin; // Starting address of the stream buffer
  UBYTE *strm_pubBufferEnd;   // Ending address of the stream buffer (past the last byte)
  UBYTE *strm_pubCurrentPos;  // Current position within the stream buffer
  UBYTE *strm_pubMaxPos;      // Furthest position that the current pointer has reached within the buffer so far

  CTString strm_strStreamDescription; // descriptive string

  DictionaryMode strm_dmDictionaryMode;    // dictionary mode of operation on this file
  SLONG strm_slDictionaryPos; // dictionary position in file (0 for no dictionary)
  INDEX strm_ctDictionaryImported;  // how many filenames were imported
  CNameTable<CTFileName> &strm_ntDictionary;  // name table for the dictionary
  CDynamicStackArray<CTFileName> strm_afnmDictionary; // dictionary is stored here
  CDynamicContainer<CSerial> strm_cserPreloaded; // [Cecil] Replacement for 'fnm_pserPreloaded' from old CTFileName

  // read the dictionary from given offset in file (internal function)
  void ReadDictionary_intenal_t(SLONG slOffset);
  // copy filename dictionary from another stream
  void CopyDictionary(CTStream &strmOther);

public:
  /* Static function enable stream handling. */
  static void EnableStreamHandling(void);
  /* Static function disable stream handling. */
  static void DisableStreamHandling(void);

#if SE1_WIN /* rcg10042001 !!! FIXME */
  /* Static function to filter exceptions and intercept access violation */
  static int ExceptionFilter(DWORD dwCode, _EXCEPTION_POINTERS *pExceptionInfoPtrs);

  /* Static function to report fatal exception error. */
  static void ExceptionFatalError(void);
#endif

protected:
  /* Default constructor. */
  CTStream(void);
  /* Destruction. */
  virtual ~CTStream(void);

  // Allocate data buffer of a specific size
  void AllocateBuffer(size_t ctSize);
  void FreeBuffer(void);

  // Update maximum reached position whenever it needs to be used
  void UpdateMaxPos(void);

public:
  /* Check if the stream can be read. -- used mainly for assertions */
  virtual BOOL IsReadable(void) = 0;
  /* Check if the stream can be written. -- used mainly for assertions */
  virtual BOOL IsWriteable(void) = 0;

  /* Read a block of data from stream. */
  virtual void Read_t(void *pvBuffer, size_t slSize); // throw char *
  /* Write a block of data to stream. */
  virtual void Write_t(const void *pvBuffer, size_t slSize); // throw char *

  /* Seek in stream. */
  virtual void Seek_t(SLONG slOffset, SeekDir sd);
  /* Set absolute position in stream. */
  virtual void SetPos_t(SLONG slPosition);
  /* Get absolute position in stream. */
  virtual SLONG GetPos_t(void);
  /* Get size of stream */
  virtual SLONG GetStreamSize(void);
  /* Get CRC32 of stream */
  virtual ULONG GetStreamCRC32_t(void);
  /* Check if file position points to the EOF */
  virtual BOOL AtEOF(void);

  /* Get description of this stream (e.g. filename for a CFileStream). */
  inline const CTString &GetDescription(void) const { return strm_strStreamDescription; };

  // [Cecil] Get path to the file opened with this stream
  virtual const CTString &GetFilePath(void) const = 0;

  // [Cecil] Get information about the expanded path to the file, if possible
  virtual const ExpandPath *GetExpandedPath(void) const { return NULL; };

  /* Read an object from stream. */
  inline CTStream &operator>>(UQUAD &ull) { Read_t(&ull, sizeof(ull)); return *this; } // [Cecil]
  inline CTStream &operator>>(SQUAD &sll) { Read_t(&sll, sizeof(sll)); return *this; } // [Cecil]
  inline CTStream &operator>>(float  &f) { Read_t( &f, sizeof( f)); return *this; } // throw char *
  inline CTStream &operator>>(double &d) { Read_t( &d, sizeof( d)); return *this; } // throw char *
  inline CTStream &operator>>(ULONG &ul) { Read_t(&ul, sizeof(ul)); return *this; } // throw char *
  inline CTStream &operator>>(UWORD &uw) { Read_t(&uw, sizeof(uw)); return *this; } // throw char *
  inline CTStream &operator>>(UBYTE &ub) { Read_t(&ub, sizeof(ub)); return *this; } // throw char *
  inline CTStream &operator>>(SLONG &sl) { Read_t(&sl, sizeof(sl)); return *this; } // throw char *
  inline CTStream &operator>>(SWORD &sw) { Read_t(&sw, sizeof(sw)); return *this; } // throw char *
  inline CTStream &operator>>(SBYTE &sb) { Read_t(&sb, sizeof(sb)); return *this; } // throw char *
#if SE1_WIN
  inline CTStream &operator>>(BOOL   &b) { Read_t( &b, sizeof( b)); return *this; } // throw char *
#endif
  /* Write an object into stream. */
  inline CTStream &operator<<(const UQUAD &ull) { Write_t(&ull, sizeof(ull)); return *this; } // [Cecil]
  inline CTStream &operator<<(const SQUAD &sll) { Write_t(&sll, sizeof(sll)); return *this; } // [Cecil]
  inline CTStream &operator<<(const float  &f) { Write_t( &f, sizeof( f)); return *this; } // throw char *
  inline CTStream &operator<<(const double &d) { Write_t( &d, sizeof( d)); return *this; } // throw char *
  inline CTStream &operator<<(const ULONG &ul) { Write_t(&ul, sizeof(ul)); return *this; } // throw char *
  inline CTStream &operator<<(const UWORD &uw) { Write_t(&uw, sizeof(uw)); return *this; } // throw char *
  inline CTStream &operator<<(const UBYTE &ub) { Write_t(&ub, sizeof(ub)); return *this; } // throw char *
  inline CTStream &operator<<(const SLONG &sl) { Write_t(&sl, sizeof(sl)); return *this; } // throw char *
  inline CTStream &operator<<(const SWORD &sw) { Write_t(&sw, sizeof(sw)); return *this; } // throw char *
  inline CTStream &operator<<(const SBYTE &sb) { Write_t(&sb, sizeof(sb)); return *this; } // throw char *
#if SE1_WIN
  inline CTStream &operator<<(const BOOL   &b) { Write_t( &b, sizeof( b)); return *this; } // throw char *
#endif

  // [Cecil] Serialize strings as filenames using special methods instead of friend operators
  void ReadFileName(CTString &fnmFileName);
  void WriteFileName(const CTString &fnmFileName);

  /* Put a line of text into stream. */
  void PutLine_t(const char *strBuffer); // throw char *
  void PutString_t(const char *strString); // throw char *

  void FPrintF_internal_t(const char *strFormat, ...) SE1_FORMAT_FUNC(2, 3); // throw char *

  // [Cecil] Wrapper with compile-time argument verification
  template<typename... Args> requires (VerifyVA<Args> && ...)
  inline void FPrintF_t(const char *strFormat, Args&&... args) {
    FPrintF_internal_t(strFormat, args...);
  };

  /* Get a line of text from stream. */
  void GetLine_t(char *strBuffer, SLONG slBufferSize, char cDelimiter='\n'); // throw char *
  void GetLine_t(CTString &strLine, char cDelimiter='\n'); // throw char *

  // [Cecil] Read chunk ID as a raw value
  ULONG GetRawID_t(void);

  // [Cecil] Wrapper for compatibility
  __forceinline CChunkID GetID_t(void) {
    return CChunkID(GetRawID_t());
  };

  // Read chunk ID as FourCC and rewind back for checking incoming data
  CChunkID PeekID_t(void);

  // [Cecil] Check whether the stream is currently at some chunk and advance forward if it is
  bool PassID_t(CChunkID cid);

  // Read chunk ID as FourCC and verify it against the expected chunk ID
  void ExpectID_t(CChunkID cidExpected);

  // Read a certain string at the current position in text data and throw if it doesn't match
  void ExpectKeyword_t(const CTString &strKeyword);

  // Read size of written data and ensure that it matches expected size before reading a block of data of that size
  void ReadSizedData_t(void *pvBuffer, size_t ctExpectedSize);

  // Write chunk ID as FourCC
  void WriteID_t(CChunkID cidSave);

  // Write specified size followed by a block of data of that size
  void WriteSizedData_t(void *pvBuffer, size_t ctSize);

  // whether or not the given pointer is coming from this stream (mainly used for exception handling)
  virtual BOOL PointerInStream(void* pPointer);

  // filename dictionary operations

  // start writing a with a dictionary
  void DictionaryWriteBegin_t(const CTFileName &fnmImportFrom, SLONG slImportOffset);
  // stop writing a with a dictionary
  void DictionaryWriteEnd_t(void);
  // start reading a with a dictionary
  SLONG DictionaryReadBegin_t(void);  // returns offset of dictionary for cross-file importing
  // stop reading a with a dictionary
  void DictionaryReadEnd_t(void);
  // preload all files mentioned in the dictionary
  void DictionaryPreload_t(void);
};

// [Cecil] Chunk ID serialization
inline CTStream &operator>>(CTStream &istr, CChunkID &t) { return istr >> t.ulID; };
inline CTStream &operator<<(CTStream &ostr, CChunkID  t) { return ostr << t.ulID; };

/*
 * CroTeam file stream class
 */
class ENGINE_API CTFileStream : public CTStream {
public:
  // [Cecil] Global overrideable flags for the CTFileStream::Open_t() wrapper method
  static ULONG ulFileStreamOpenFlags;

  // [Cecil] Global overrideable flags for the CTFileStream::Create_t() wrapper method
  static ULONG ulFileStreamCreateFlags;

private:
  FILE *fstrm_pFile;    // ptr to opened file
  IZip::Handle_t fstrm_pZipHandle; // handle of zip-file entry
  BOOL fstrm_bReadOnly;  // set if file is opened in read-only mode
  CTString fstrm_strOriginalPath; // [Cecil] Original path to the file that was used to open the stream (may be relative)
  ExpandPath fstrm_expath; // [Cecil] Information about the expanded path to some file for reading or for writing

public:
  /* Default constructor. */
  CTFileStream(void);
  /* Destructor. */
  virtual ~CTFileStream(void);

  // [Cecil] Open an existing file with some flags
  void OpenEx_t(const CTString &fnm, ULONG ulFlags, CTStream::OpenMode om = CTStream::OM_READ);

  // [Cecil] Create a new file with some flags
  void CreateEx_t(const CTString &fnm, ULONG ulFlags);

  // [Cecil] Wrappers for compatibility
  __forceinline void Open_t(const CTString &fnm, CTStream::OpenMode om = CTStream::OM_READ) {
    OpenEx_t(fnm, ulFileStreamOpenFlags, om);
  };

  __forceinline void Create_t(const CTString &fnm) {
    CreateEx_t(fnm, ulFileStreamCreateFlags);
  };

  // [Cecil] Set EDirListFlags flags for CTFileStream::Open_t()
  static inline void SetOpenFlags(ULONG ulFlags);

  // [Cecil] Set flags for CTFileStream::Open_t() to the default value
  static inline void ResetOpenFlags(void);

  // [Cecil] Set EDirListFlags flags for CTFileStream::Create_t()
  static inline void SetCreateFlags(ULONG ulFlags);

  // [Cecil] Set flags for CTFileStream::Create_t() to the default value
  static inline void ResetCreateFlags(void);

  /* Close an open file. */
  void Close(void);
  /* Get CRC32 of stream */
  virtual ULONG GetStreamCRC32_t(void);

  /* Read a block of data from stream. */
  virtual void Read_t(void *pvBuffer, size_t slSize); // throw char *
  /* Write a block of data to stream. */
  virtual void Write_t(const void *pvBuffer, size_t slSize); // throw char *

  /* Seek in stream. */
  virtual void Seek_t(SLONG slOffset, enum SeekDir sd); // throw char *
  /* Set absolute position in stream. */
  virtual void SetPos_t(SLONG slPosition); // throw char *
  /* Get absolute position in stream. */
  virtual SLONG GetPos_t(void); // throw char *
  /* Get size of stream */
  virtual SLONG GetStreamSize(void);
  /* Check if file position points to the EOF */
  virtual BOOL AtEOF(void);

  // [Cecil] Get path to the file opened with this stream
  virtual const CTString &GetFilePath(void) const {
    return fstrm_strOriginalPath;
  };

  // [Cecil] Get information about the expanded path to the file
  virtual const ExpandPath *GetExpandedPath(void) const {
    return &fstrm_expath;
  };

  // whether or not the given pointer is coming from this stream (mainly used for exception handling)
  virtual BOOL PointerInStream(void* pPointer);

  // from CTStream
  inline virtual BOOL IsWriteable(void) { return !fstrm_bReadOnly; };
  inline virtual BOOL IsReadable(void) { return TRUE; };
};

/*
 * CroTeam memory stream class
 */
class ENGINE_API CTMemoryStream : public CTStream {
private:
  BOOL mstrm_bReadable;      // set if stream is readable
  BOOL mstrm_bWriteable;     // set if stream is writeable
  INDEX mstrm_ctLocked;      // counter for buffer locking

public:
  /* Create dynamically resizing stream for reading/writing. */
  CTMemoryStream(void);
  /* Create static stream from given buffer. */
  CTMemoryStream(void *pvBuffer, SLONG slSize, CTStream::OpenMode om = CTStream::OM_READ);
  /* Destructor. */
  virtual ~CTMemoryStream(void);

  /* Lock the buffer contents and it's size. */
  void LockBuffer(void **ppvBuffer, SLONG *pslSize);
    /* Unlock buffer. */
  void UnlockBuffer(void);

  // [Cecil] Get path to the file opened with this stream
  virtual const CTString &GetFilePath(void) const;

  // whether or not the given pointer is coming from this stream (mainly used for exception handling)
  virtual BOOL PointerInStream(void* pPointer);

  // memory stream can be opened only for reading and writing
  virtual BOOL IsWriteable(void);
  virtual BOOL IsReadable(void);
};

// [Cecil] Directory for separate user-made modifications
#define SE1_MODS_SUBDIR "Mods\\"

// [Cecil] Exported from the engine; makes a string copy of the path to match
ENGINE_API BOOL FileMatchesList(CDynamicStackArray<CTFileName> &afnm, CTString fnm);

// Test if a file exists.
ENGINE_API BOOL FileExists(const CTFileName &fnmFile);
// Test if a file exists for writing. 
// (this is can be diferent than normal FileExists() if a mod uses basewriteexclude.lst
ENGINE_API BOOL FileExistsForWriting(const CTFileName &fnmFile);
// Get file timestamp
ENGINE_API SLONG GetFileTimeStamp_t(const CTFileName &fnmFile); // throw char *
// Get CRC32 of a file
ENGINE_API ULONG GetFileCRC32_t(const CTFileName &fnmFile); // throw char *
// Test if a file is read only (also returns FALSE if file does not exist)
ENGINE_API BOOL IsFileReadOnly(const CTFileName &fnmFile);
// Delete a file (called 'remove' to avid name clashes with win32)
ENGINE_API BOOL RemoveFile(const CTFileName &fnmFile);

// [Cecil] New flags for using specific paths in specified directories using various methods that accept flags
enum EDirListFlags {
  DLI_RECURSIVE   = (1 << 0), // Look into subdirectories
  DLI_SEARCHGAMES = (1 << 1), // Search directories of other games
  DLI_SEARCHEXTRA = (1 << 2), // Search extra content directories
  DLI_REUSELIST   = (1 << 3), // Reuse existing entries in the provided list
  DLI_ONLYMOD     = (1 << 4), // List files exclusively from the mod directory
  DLI_ONLYGRO     = (1 << 5), // List files exclusively from GRO packages
  DLI_IGNOREMOD   = (1 << 6), // Ignore extra files from the mod
  DLI_IGNORELISTS = (1 << 7), // Ignore include/exclude lists, if playing a mod
  DLI_IGNOREGRO   = (1 << 8), // Ignore files from GRO packages
};

// [Cecil] Set EDirListFlags flags for CTFileStream::Open_t()
void CTFileStream::SetOpenFlags(ULONG ulFlags) {
  ulFileStreamOpenFlags = ulFlags;
};

// [Cecil] Set flags for CTFileStream::Open_t() to the default value
void CTFileStream::ResetOpenFlags(void) {
  ulFileStreamOpenFlags = DLI_SEARCHGAMES;
};

// [Cecil] Set EDirListFlags flags for CTFileStream::Create_t()
void CTFileStream::SetCreateFlags(ULONG ulFlags) {
  ulFileStreamCreateFlags = ulFlags;
};

// [Cecil] Set flags for CTFileStream::Create_t() to the default value
void CTFileStream::ResetCreateFlags(void) {
  ulFileStreamCreateFlags = 0;
};

// make a list of all files in a directory
ENGINE_API void MakeDirList(
  CDynamicStackArray<CTFileName> &adeDir, 
  const CTFileName &fnmDir,     // directory to list
  const CTString &strPattern,   // pattern for each file to match ("" matches all)
  ULONG ulFlags                 // additional flags
);

// [Cecil] Full path to the launched executable (replacement for old '_fnmApplicationPath + _fnmApplicationExe')
ENGINE_API extern const CTFileName &_fnmFullExecutablePath;

// [Cecil] NOTE: Use ExpandPath::ModDir() to get absolute path to the mod subdirectory (e.g. "C:\\SeriousSam\\Mods\\MyMod\\")
// Subdirectory of the currently active mod relative to the game directory (e.g. "Mods\\MyMod\\"), otherwise empty
ENGINE_API extern CTFileName _fnmMod;

// global string with current name (the parameter that is passed on cmdline)
ENGINE_API extern CTString _strModName;

// global string with url to be shown to users that don't have the mod installed
// (should be set by game.dll)
ENGINE_API extern CTString _strModURL;

// [Cecil] Extra content directory
struct ExtraContentDir_t {
  CTString fnmPath; // Absolute path to the directory
  BOOL bGame; // Whether it's another game installation or a simple collection of packages

  ExtraContentDir_t() {
    Clear();
  };

  inline void Clear(void) {
    fnmPath = "";
    bGame = FALSE;
  };
};

// [Cecil] List of extra content directories
ENGINE_API extern CDynamicStackArray<ExtraContentDir_t> _aContentDirs;

#endif  /* include-once check. */
