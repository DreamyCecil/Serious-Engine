/* Copyright (c) 2002-2012 Croteam Ltd.
   Copyright (c) 2025 Dreamy Cecil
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

#include <Engine/Base/Stream.h>

#include <unordered_set>

// Default constructor
template<class Type>
CResourceStock<Type>::CResourceStock()
{
};

// Destructor
template<class Type>
CResourceStock<Type>::~CResourceStock()
{
  // Free all unused elements of the stock
  FreeUnused_internal(true);
};

// Obtain an object from stock - loads if not loaded
template<class Type>
Type *CResourceStock<Type>::Obtain_internal_t(const CTFileName &fnmFileName)
{
  // [Cecil] Try inserting a new object in the stock if it doesn't exist
  auto pairNew = st_mapObjects.try_emplace(fnmFileName);
  Type *&ptNew = pairNew.first->second;

  // If it didn't exist before and was just added, create and load the object
  if (pairNew.second) {
    ptNew = new Type;

    try {
      ptNew->Load_t(fnmFileName);

    // Remove the object from the table if it fails to load
    } catch (char *) {
      delete ptNew; // Erasing from the table invalidates the pointer, so delete it first
      st_mapObjects.erase(pairNew.first);
      throw;
    }

    //ASSERT(!ptNew->IsUsed());
  }

  // Mark that it's used now and return it
  ptNew->MarkUsed();
  return ptNew;
};

// Release an object when it's not needed any more
template<class Type>
void CResourceStock<Type>::Release_internal(Type *ptObject) {
  // Mark that it is used once less
  ptObject->MarkUnused();

  // If it is not used at all anymore and should be freed automatically
  if (!ptObject->IsUsed() && ptObject->IsAutoFreed()) {
    // [Cecil] Remove it from the table by the filename and delete it
    st_mapObjects.erase(ptObject->GetName());
    delete ptObject;
  }
};

// Free all unused elements from the stock
template<class Type>
void CResourceStock<Type>::FreeUnused_internal(bool bDisregardLifeTime) {
  // [Cecil] Disregard lifetime if not trying to store it anyway
  bDisregardLifeTime |= (fil_iPostUseStockLifetime <= 0);

  // [Cecil] Keep track of objects whose lifetime has already been checked
  std::unordered_set<Type *> aLifetimeChecked;

  // [Cecil] NOTE: This is done in a loop in order to keep freeing objects that depend on each other.
  // For example: Freeing CEntityClass with 0 uses may remove a reference to another CEntityClass with 1 use,
  // which will result in 0 uses of that CEntityClass, which will end up being freed too on the next loop cycle
  bool bAnyRemoved;

  do {
    bAnyRemoved = false;

    for (auto it = st_mapObjects.begin(); it != st_mapObjects.end();) {
      Type *pObject = it->second;
      bool bFreeObject = !pObject->IsUsed();

      // [Cecil] If taking lifetime into account and the object can be freed
      if (!bDisregardLifeTime && bFreeObject) {
        // Decrease its lifetime only a single time
        if (!aLifetimeChecked.contains(pObject)) {
          pObject->DecreaseLifeTime();
          aLifetimeChecked.insert(pObject);
        }

        // And free it only after its lifetime has ended
        bFreeObject = (pObject->GetLifeTime() == 0);
      }

      // Free the object if it's not used anymore and get the next valid iterator
      if (bFreeObject) {
        delete pObject;
        it = st_mapObjects.erase(it);

        bAnyRemoved = true;

      // Otherwise simply advance
      } else {
        ++it;
      }
    }

  // Go for as long as there is something to remove
  } while (bAnyRemoved);
};

// Calculate amount of memory used by all objects in the stock
template<class Type>
SLONG CResourceStock<Type>::CalculateUsedMemory(void)
{
  SLONG slUsedTotal = 0;

  // Go through all stock objects
  for (auto &[fnm, pObject] : st_mapObjects) {
    SLONG slUsedByObject = pObject->GetUsedMemory();

    // Invalid memory
    if (slUsedByObject < 0) {
      return -1;
    }

    // Add used memory to the total amount of memory
    slUsedTotal += slUsedByObject;
  }

  return slUsedTotal;
};

// Dump memory usage report into a file
template<class Type>
void CResourceStock<Type>::DumpMemoryUsage_t(CTStream &strm)
{
  CTString strLine;
  SLONG slUsedTotal = 0;

  // Go through all stock objects
  for (auto &[fnm, pObject] : st_mapObjects) {
    SLONG slUsedByObject = pObject->GetUsedMemory();

    // Invalid memory
    if (slUsedByObject < 0) {
      strm.PutLine_t("Error!");
      return;
    }

    // Print out memory usage of this object
    strLine.PrintF("%7.1fk %s(%u) %s", slUsedByObject / 1024.0f,
      pObject->GetName().ConstData(), (ULONG)pObject->GetUsedCount(), pObject->GetDescription().ConstData());

    strm.PutLine_t(strLine.ConstData());
  }
};

// Get number of total elements in stock
template<class Type>
size_t CResourceStock<Type>::GetTotalCount(void) {
  return st_mapObjects.size();
};

// Get number of used elements in stock
template<class Type>
size_t CResourceStock<Type>::GetUsedCount(void)
{
  size_t ctUsed = 0;

  // Go through all stock objects and count used ones
  for (auto &[fnm, pObject] : st_mapObjects) {
    if (pObject->IsUsed()) ctUsed++;
  }

  return ctUsed;
};
