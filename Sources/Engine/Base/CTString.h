/* Copyright (c) 2002-2012 Croteam Ltd. 
   Copyright (c) 2023-2024 Dreamy Cecil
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

#ifndef SE_INCL_CTSTRING_H
#define SE_INCL_CTSTRING_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Base/Types.h>
#include <Engine/Base/Assert.h>

#include <concepts>
#include <type_traits>

// [Cecil] Concept for verifying types of variadic arguments (only integral types, enums and raw strings)
template<typename T>
concept VerifyVA = std::is_arithmetic_v<std::decay_t<T>> || std::is_enum_v<std::decay_t<T>>
  || std::same_as<std::decay_t<T>, const char *> || std::same_as<std::decay_t<T>, char *>;

/*
 * Main string class
 */
class ENGINE_API CTString {
// [Cecil] Use Data() or ConstData() from the outside instead of the field
private:
  char *str_String;         // pointer to memory holding the character string

public:
  static constexpr size_t npos = size_t(-1); // [Cecil] Invalid character index

public:
  /* Default constructor. */
  inline CTString(void);
  /* Copy constructor. */
  inline CTString(const CTString &strOriginal);
  // [Cecil] Constructor from character string with optional offset and amount of characters
  inline CTString(const char *strCharString, size_t iFrom = 0, size_t ct = npos);

  // [Cecil] Constructor with formatting and compile-time argument verification
  template<typename... Args> requires (VerifyVA<Args> && ...)
  inline CTString(INDEX iDummy, const char *strFormat, Args&&... args) : CTString() {
    PrintF_internal(strFormat, args...);
  };

  /* Destructor. */
  inline ~CTString();
  /* Clear the object. */
  inline void Clear(void);

  /* Conversion into character string. */
  inline operator const char*() const {
    ASSERT(IsValid());
    return str_String;
  };

  /* Assignment. */
  inline CTString &operator=(const char *strCharString);
  inline CTString &operator=(const CTString &strOther);

  /* Check if string data is valid. */
  BOOL IsValid(void) const;

  // return length of the string
  inline INDEX Length(void) const { return (INDEX)strlen(str_String); };
  INDEX LengthNaked(void) const;

  // strip decorations from the string
  CTString Undecorated(void) const;

  // [Cecil] Replace all occurrences of a specific string with another string, instead of just the first one
  // Returns the amount of replaced substrings
  size_t ReplaceSubstr(const CTString &strOld, const CTString &strNew);

  // [Cecil] Replace specific character in the entire string
  // Returns the amount of replaced characters
  size_t ReplaceChar(char chOld, char chNew);

  /* Check if has given prefix */
  BOOL HasPrefix( const CTString &strPrefix) const;
  /* Remove given prefix string from this string */
  BOOL RemovePrefix( const CTString &strPrefix);
  /* Trim the string to contain at most given number of characters. */
  INDEX TrimLeft(  INDEX ctCharacters);
  INDEX TrimRight( INDEX ctCharacters);
  /* Trim the string from spaces. */
  INDEX TrimSpacesLeft(void);
  INDEX TrimSpacesRight(void);
  /* Calcuate hashing value for the string. */
  UQUAD GetHash(void) const; // [Cecil] 64-bit hash
  // retain only first line of the string
  void OnlyFirstLine(void);

  /* Equality comparison. */
  BOOL operator==(const CTString &strOther) const;
  BOOL operator==(const char *strOther) const;
  ENGINE_API friend BOOL operator==(const char *strThis, const CTString &strOther);
  /* Inequality comparison. */
  BOOL operator!=(const CTString &strOther) const;
  BOOL operator!=(const char *strOther) const;
  ENGINE_API friend BOOL operator!=(const char *strThis, const CTString &strOther);
  // wild card comparison (other string may contain wildcards)
  BOOL Matches(const CTString &strOther) const;
  BOOL Matches(const char *strOther) const;

  /* String concatenation. */
  CTString operator+(const CTString &strSecond) const;
  CTString &operator+=(const CTString &strSecond);
  ENGINE_API friend CTString operator+(const char *strFirst, const CTString &strSecond);

  // split string in two strings at specified position (char AT splitting position goes to str2)
  void Split( INDEX iPos, CTString &str1, CTString &str2) const;
  void InsertChar( INDEX iPos, char cChr); // insert char at position
  void DeleteChar( INDEX iPos); // delete char at position

  /* Read from stream. */
  ENGINE_API friend CTStream &operator>>(CTStream &strmStream, CTString &strString);
  // [Cecil] Read filename flag
  void ReadFromText_t(CTStream &strmStream, const CTString &strKeyword, BOOL bFileName = FALSE);
  /* Write to stream. */
  ENGINE_API friend CTStream &operator<<(CTStream &strmStream, const CTString &strString);

  /* Load an entire text file into a string. */
  void Load_t(const CTString &fnmFile);  // throw char *
  void LoadKeepCRLF_t(const CTString &fnmFile);  // throw char *
  void ReadUntilEOF_t(CTStream &strmStream);  // throw char *
  /* Save an entire string into a text file. */
  void Save_t(const CTString &fnmFile) const;  // throw char *
  void SaveKeepCRLF_t(const CTString &fnmFile) const;  // throw char *

  // [Cecil] Print formatted to a string (original method)
  INDEX PrintF_internal(const char *strFormat, ...) SE1_FORMAT_FUNC(2, 3);

  // [Cecil] Print formatted to a string (wrapper with compile-time argument verification)
  template<typename... Args> requires (VerifyVA<Args> && ...)
  inline INDEX PrintF(const char *strFormat, Args&&... args) {
    return PrintF_internal(strFormat, args...);
  };

  INDEX VPrintF(const char *strFormat, va_list arg);
  // Scan formatted from a string
  INDEX ScanF(const char *strFormat, ...) const;

  // variable management functions
  void LoadVar(const CTString &fnmFile);
  void SaveVar(const CTString &fnmFile) const;

  // [Cecil] Split a string using a character delimiter
  template<typename TypeContainer>
  void CharSplit(const char chDelimiter, TypeContainer &aStrings) const {
    size_t iLast = 0;
    size_t iPos = Find(chDelimiter);

    while (iPos != npos) {
      aStrings.push_back(Substr(iLast, iPos - iLast));

      iPos += 1; // Skip delimiter
      iLast = iPos; // Remember position after the delimiter
      iPos = Find(chDelimiter, iPos); // Get position of the next one
    }

    // Last token
    aStrings.push_back(Substr(iLast));
  };

  // [Cecil] Split a string using a string delimiter
  template<typename TypeContainer>
  void StringSplit(const CTString &strDelimiter, TypeContainer &aStrings) const {
    const size_t iSize = strDelimiter.Length();

    size_t iLast = 0;
    size_t iPos = Find(strDelimiter);

    while (iPos != npos) {
      aStrings.push_back(Substr(iLast, iPos - iLast));

      // Skip delimiter
      iPos += iSize;

      // Remember position after the delimiter
      iLast = iPos;

      // Get position of the next one
      iPos = Find(strDelimiter, iPos);
    }

    // Last token
    aStrings.push_back(Substr(iLast));
  };

// [Cecil] Extra methods
public:

  // Retrieve string data
  inline char *Data(void) {
    return str_String;
  };

  // Retrieve constant string data
  inline const char *ConstData(void) const {
    return str_String;
  };

  // Assign a new string consisting of a specific character
  inline void Fill(size_t ct, char ch);

  // Resize the character array to fit a specific amount of characters
  // If amount is higher than the current length, nullifies the rest of the characters
  // If amount is lower than the current length, cuts off the characters at the end
  void Resize(size_t ct);

  // Convert all characters to lowercase
  CTString ToLower(void) const;

  // Convert all characters to uppercase
  CTString ToUpper(void) const;

  // Erase a portion of characters from the middle of the string
  CTString &Erase(size_t iFrom, size_t ct = npos);

  // Extract substring from the string
  __forceinline CTString Substr(size_t iFrom, size_t ct = npos) const {
    return CTString(str_String, iFrom, ct);
  };

// [Cecil] New methods for searching
public:

  // Find substring within the string
  const char *GetSubstr(const char *strSub, size_t iFrom = 0) const;
  inline const char *GetSubstr(const CTString &strSub, size_t iFrom = 0) const {
    return GetSubstr(strSub.ConstData(), iFrom);
  };

  // Find character within the string
  char *GetChar(char ch, size_t iFrom = 0) const;

  // Find substring position in a string
  size_t Find(const char *strSub, size_t iFrom = 0) const;
  inline size_t Find(const CTString &strSub, size_t iFrom = 0) const {
    return Find(strSub.ConstData(), iFrom);
  };

  // Find character position in a string
  size_t Find(char ch, size_t iFrom = 0) const;

  // Deprecated method left for compatibility
  INDEX FindSubstr(const CTString &strSub) {
    return (INDEX)Find(strSub.str_String);
  };

  // Find last substring position in a string
  size_t RFind(const char *strSub, size_t iFrom = npos) const;
  inline size_t RFind(const CTString &strSub, size_t iFrom = npos) const {
    return RFind(strSub.ConstData(), iFrom);
  };

  // Find last character position in a string
  size_t RFind(char ch, size_t iFrom = npos) const;

  // Find first occurrence of any of the characters
  size_t FindFirstOf(const char *str, size_t iFrom = 0) const;

  // Find first absence of any of the characters
  size_t FindFirstNotOf(const char *str, size_t iFrom = 0) const;

  // Find last occurrence of any of the characters
  size_t FindLastOf(const char *str, size_t iFrom = npos) const;

  // Find last absence of any of the characters
  size_t FindLastNotOf(const char *str, size_t iFrom = npos) const;

// [Cecil] New path and filename methods
public:

  // Check if there's a path separator character at some position
  bool PathSeparatorAt(size_t i) const;

  // Remove directory from the filename
  CTString NoDir(void) const;

  // Remove extension from the filename
  CTString NoExt(void) const;

  // Get name of the file
  CTString FileName(void) const;

  // Get path to the file
  CTString FileDir(void) const;

  // Get file extension with the period
  CTString FileExt(void) const;

  // Go up the path until a certain directory
  size_t GoUpUntilDir(CTString strDirName) const;

  // Normalize the path taking "backward" and "current" directories into consideration
  // E.g. "abc\\sub1\\../sub2/./qwe" -> "abc\\sub2\\qwe"
  void NormalizePath(void);

  // Get length of the root name, if there's any
  size_t RootNameLength(void) const;

  // Check if the path starts with a root name (e.g. "C:" or "//server/abc")
  inline bool HasRootName(void) const {
  #if !SE1_WIN
    return false;
  #else
    return RootNameLength() != 0;
  #endif
  };

  // Check if the path starts with a root directory (e.g. "C:/" or "//server/abc/" or "/")
  inline bool HasRootDirectory(void) const {
  #if !SE1_WIN
    const size_t ctRoot = 0;
  #else
    const size_t ctRoot = RootNameLength();
  #endif
    return (size_t)Length() > ctRoot && PathSeparatorAt(ctRoot);
  };

  // Check if it's a full path
  inline bool IsAbsolute(void) const {
  #if !SE1_WIN
    return HasRootDirectory();
  #else
    return HasRootName() && HasRootDirectory();
  #endif
  };

  // Check if it's a relative path
  inline bool IsRelative() const {
    return !IsAbsolute();
  };

  // Convert from a relative path to an absolute path and add missing backslashes
  // Returns TRUE if the path becomes absolute as a result
  BOOL SetFullDirectory(void);

// [Cecil] Migrated methods from CTFileName
public:

  // [Cecil] Reworked to remove absolute path to the game or mod resources, leaving relative paths alone
  // and throwing if the absolute path is outside the directory with game/mod resources, for example:
  // Game root:      "C:/SeriousSam/"
  // Game resources: "C:/SeriousSam/Content/"
  // Mod resources:  "C:/SeriousSam/Mods/MyMod/"
  // 1. "C:/SeriousSam/Content/Levels/MyLevel.wld"    -> "Levels/MyLevel.wld"
  // 2. "C:/SeriousSam/Mods/MyMod/Levels/MyLevel.wld" -> "Levels/MyLevel.wld" if mod is active, otherwise THROW
  // 3. "C:/SeriousSam/Levels/MyLevel.wld"            -> THROW
  // 4. "C:/SamTFE/Levels/MyLevel.wld"                -> THROW
  void RemoveApplicationPath_t(void);

  // Filename is its own name (used for storing in nametable)
  inline const CTString &GetName(void) const {
    return *this;
  };
};

// [Cecil] Alias for compatibility
typedef CTString CTFileName;

// [Cecil] Migrated macros for defining a literal filename in code (EFNM = EXE filename)
#define CTFILENAME(string) CTString("EFNM" string, 4)
#define DECLARE_CTFILENAME(name, string) CTString name("EFNM" string, 4)

#include <Engine/Base/CTString.inl>

// [Cecil] Hashing function for compatibility with STL
namespace std {
  template<class Key> struct hash;

  template<> struct hash<CTString> {
    inline size_t operator()(const CTString &str) const noexcept {
      return static_cast<size_t>(str.GetHash());
    };
  };
};

#endif  /* include-once check. */

