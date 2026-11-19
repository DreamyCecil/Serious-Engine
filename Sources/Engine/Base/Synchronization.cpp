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

#include "StdH.h"

#include <Engine/Base/Synchronization.h>

#if SE1_SINGLE_THREAD // [Cecil] Disable all synchronization on the same thread

CTCriticalSection::CTCriticalSection(void) {};
CTCriticalSection::~CTCriticalSection(void) {};

CTSingleLock::CTSingleLock(CTCriticalSection *pcs, BOOL bLock) {};

CTSingleLock::~CTSingleLock(void) {};
void CTSingleLock::Lock(void) {};
BOOL CTSingleLock::TryToLock(void) { return TRUE; };
BOOL CTSingleLock::IsLocked(void) { return TRUE; };
void CTSingleLock::Unlock(void) {};

#else // [Cecil] Use std::recursive_mutex from C++11

CTCriticalSection::CTCriticalSection(void) : cs_eIndex(EThreadMutexType::E_MTX_INVALID)
{
  cs_pMutex = new std::recursive_mutex;
};

CTCriticalSection::~CTCriticalSection(void) {
  delete cs_pMutex;
};

CTSingleLock::CTSingleLock(CTCriticalSection *pcs, BOOL bLock) : sl_lock(*pcs->cs_pMutex, std::defer_lock)
{
  if (bLock) {
    Lock();
  }
};

CTSingleLock::~CTSingleLock(void) {
  if (IsLocked()) {
    Unlock();
  }
};

void CTSingleLock::Lock(void) {
  ASSERT(!IsLocked());

  if (!IsLocked()) {
    sl_lock.lock();
  }
};

BOOL CTSingleLock::TryToLock(void) {
  ASSERT(!IsLocked());

  if (!IsLocked()) {
    return sl_lock.try_lock();
  }

  return TRUE;
};

// [Cecil] NOTE: Usage of this method seems redundant during locking/unlocking and I'm not sure if owns_lock() is what I should be
// using here but I just don't know whether the internal mechanism of std::unique_lock is the exact same as vanilla CTSingleLock
BOOL CTSingleLock::IsLocked(void) {
  return sl_lock.owns_lock();
};

void CTSingleLock::Unlock(void) {
  ASSERT(IsLocked());

  if (IsLocked()) {
    sl_lock.unlock();
  }
};

#endif // SE1_SINGLE_THREAD
