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

#ifndef SE_INCL_ERRORREPORTING_H
#define SE_INCL_ERRORREPORTING_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

// [Cecil] Original methods
ENGINE_API extern void ThrowF_internal_t(const char *strFormat, ...) SE1_FORMAT_FUNC(1, 2);
ENGINE_API extern void FatalError_internal(const char *strFormat, ...) SE1_FORMAT_FUNC(1, 2);
ENGINE_API extern void ErrorMessage_internal(const char *strFormat, ...) SE1_FORMAT_FUNC(1, 2); // [Cecil]
ENGINE_API extern void WarningMessage_internal(const char *strFormat, ...) SE1_FORMAT_FUNC(1, 2);
ENGINE_API extern void InfoMessage_internal(const char *strFormat, ...) SE1_FORMAT_FUNC(1, 2);
ENGINE_API extern BOOL YesNoMessage_internal(const char *strFormat, ...) SE1_FORMAT_FUNC(1, 2);

// [Cecil] Throw an exception of formatted string (wrapper with compile-time argument verification)
template<typename... Args> requires (VerifyVA<Args> && ...)
inline void ThrowF_t(const char *strFormat, Args&&... args) {
  ThrowF_internal_t(strFormat, args...);
};

// [Cecil] Report error and terminate program (wrapper with compile-time argument verification)
template<typename... Args> requires (VerifyVA<Args> && ...)
inline void FatalError(const char *strFormat, Args&&... args) {
  FatalError_internal(strFormat, args...);
};

// [Cecil] Report error without terminating the program (wrapper with compile-time argument verification)
template<typename... Args> requires (VerifyVA<Args> && ...)
inline void ErrorMessage(const char *strFormat, Args&&... args) {
  ErrorMessage_internal(strFormat, args...);
};

// [Cecil] Report warning without terminating program (wrapper with compile-time argument verification)
template<typename... Args> requires (VerifyVA<Args> && ...)
inline void WarningMessage(const char *strFormat, Args&&... args) {
  WarningMessage_internal(strFormat, args...);
};

// [Cecil] Report information message to user (wrapper with compile-time argument verification)
template<typename... Args> requires (VerifyVA<Args> && ...)
inline void InfoMessage(const char *strFormat, Args&&... args) {
  InfoMessage_internal(strFormat, args...);
};

// [Cecil] Ask user for yes/no answer (wrapper with compile-time argument verification)
template<typename... Args> requires (VerifyVA<Args> && ...)
inline BOOL YesNoMessage(const char *strFormat, Args&&... args) {
  return YesNoMessage_internal(strFormat, args...);
};

/* Get the description string for windows error code. */
ENGINE_API extern const CTString GetWindowsError(DWORD dwWindowsErrorCode);


#endif  /* include-once check. */

