/* Copyright (c) 2002-2012 Croteam Ltd.
   Copyright (c) 2026 Dreamy Cecil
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

#include "StdAfx.h"

#include "Map.h"

// Whether the current map is for The First Encounter
bool _bMapTFE = false;

// Determine map type from level name (true = TFE; false = TSE)
bool ScanLevelName(const CTString &strLevelName) {
  INDEX u, v;

  // TSE level
  if (strLevelName.ScanF("%01d_%01d_", &u, &v) == 2) return false;

  // TFE level
  if (strLevelName.ScanF("%02d_", &u) == 1) return true;

  // Unknown type
  return false;
};

// Determine map type from level name and return its index (true = TFE; false = TSE)
bool ScanLevelName(INDEX &iLevel, const CTString &strLevelName) {
  INDEX u, v;
  iLevel = -1;

  // TSE level
  if (strLevelName.ScanF("%01d_%01d_", &u, &v) == 2) {
    iLevel = u * 10 + v;

    extern void RemapLevelNames(INDEX &iLevel);
    RemapLevelNames(iLevel);
    return false;
  }

  // TFE level
  if (strLevelName.ScanF("%02d_", &iLevel) == 1) {
    iLevel++; // Skip intro level because it doesn't exist
    return true;
  }

  // Unknown type
  return false;
};

static CStaticArray<CTextureObject> _atoIcons;
static CTextureObject _toPathDot;
static CTextureObject _toMapBcgLD;
static CTextureObject _toMapBcgLU;
static CTextureObject _toMapBcgRD;
static CTextureObject _toMapBcgRU;

static void ReleaseMapData(void) {
  for (INDEX iIcon = 0; iIcon < _atoIcons.Count(); iIcon++) {
    _atoIcons[iIcon].SetData(NULL);
  }
  _atoIcons.Clear();

  _toPathDot.SetData(NULL);
  _toMapBcgLD.SetData(NULL);
  _toMapBcgLU.SetData(NULL);
  _toMapBcgRD.SetData(NULL);
  _toMapBcgRU.SetData(NULL);
};

static bool ObtainMapData(void) {
  // Load new textures for a new map type only once
  static INDEX iLastMapTFE = -1;
  const INDEX iMapTFE = static_cast<INDEX>(_bMapTFE);

  static bool bLastResult = false;

  if (iLastMapTFE == iMapTFE) return bLastResult;
  iLastMapTFE = iMapTFE;

  // Reset textures
  ReleaseMapData();

  try {
    if (_bMapTFE) {
      _atoIcons.New(16);
      _atoIcons[ 0].SetData(NULL); // No intro in TFE
      _atoIcons[ 1].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level00.tex"));
      _atoIcons[ 2].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level01.tex"));
      _atoIcons[ 3].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level02.tex"));
      _atoIcons[ 4].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level03.tex"));
      _atoIcons[ 5].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level04.tex"));
      _atoIcons[ 6].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level05.tex"));
      _atoIcons[ 7].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level06.tex"));
      _atoIcons[ 8].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level07.tex"));
      _atoIcons[ 9].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level08.tex"));
      _atoIcons[10].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level09.tex"));
      _atoIcons[11].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level10.tex"));
      _atoIcons[12].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level11.tex"));
      _atoIcons[13].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level12.tex"));
      _atoIcons[14].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level13.tex"));
      _atoIcons[15].SetData_t(CTFILENAME("Textures\\Computer\\Map\\Level14.tex"));

      _toPathDot.SetData_t(CTFILENAME("Textures\\Computer\\Map\\PathDot.tex"));
      _toMapBcgLD.SetData_t(CTFILENAME("Textures\\Computer\\Map\\MapBcgLD.tex"));
      _toMapBcgLU.SetData_t(CTFILENAME("Textures\\Computer\\Map\\MapBcgLU.tex"));
      _toMapBcgRD.SetData_t(CTFILENAME("Textures\\Computer\\Map\\MapBcgRD.tex"));
      _toMapBcgRU.SetData_t(CTFILENAME("Textures\\Computer\\Map\\MapBcgRU.tex"));

    } else {
      _atoIcons.New(13);
      _atoIcons[ 0].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Book.tex"));
      _atoIcons[ 1].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level00.tex"));
      _atoIcons[ 2].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level01.tex"));
      _atoIcons[ 3].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level02.tex"));
      _atoIcons[ 4].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level03.tex"));
      _atoIcons[ 5].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level04.tex"));
      _atoIcons[ 6].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level05.tex"));
      _atoIcons[ 7].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level06.tex"));
      _atoIcons[ 8].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level07.tex"));
      _atoIcons[ 9].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level08.tex"));
      _atoIcons[10].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level09.tex"));
      _atoIcons[11].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level10.tex"));
      _atoIcons[12].SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\Level11.tex"));

      _toPathDot.SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\PathDot.tex"));
      _toMapBcgLD.SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\MapBcgLD.tex"));
      _toMapBcgLU.SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\MapBcgLU.tex"));
      _toMapBcgRD.SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\MapBcgRD.tex"));
      _toMapBcgRU.SetData_t(CTFILENAME("TexturesMP\\Computer\\Map\\MapBcgRU.tex"));
    }

    // Force constant textures
    for (INDEX iIcon = 0; iIcon < _atoIcons.Count(); iIcon++) {
      CTextureData *ptd = (CTextureData *)_atoIcons[iIcon].GetData();
      if (ptd != NULL) ptd->Force(TEX_CONSTANT);
    }

    ((CTextureData *)_toPathDot.GetData())->Force(TEX_CONSTANT);
    ((CTextureData *)_toMapBcgLD.GetData())->Force(TEX_CONSTANT);
    ((CTextureData *)_toMapBcgLU.GetData())->Force(TEX_CONSTANT);
    ((CTextureData *)_toMapBcgRD.GetData())->Force(TEX_CONSTANT);
    ((CTextureData *)_toMapBcgRU.GetData())->Force(TEX_CONSTANT);
    bLastResult = true;

  } catch (char *strError) {
    CPrintF("%s\n", strError);

    // Release whatever data has been loaded on error
    ReleaseMapData();
    bLastResult = false;
  }

  return bLastResult;
};

bool RenderMap(CDrawPort *pdp, ULONG ulLevelMask, CProgressHookInfo *pphi) {
  // Map resources could not be loaded
  if (!ObtainMapData()) return false;

  constexpr PIX2D vpixImage{512, 480};
  const PIX2D vpixCenter(pdp->GetWidth() / 2, pdp->GetHeight() / 2);

  // Multiplied by 2 to undo the centering and get the drawport resolution
  const FLOAT fMinRatio = Min((FLOAT)vpixCenter(1) / (FLOAT)vpixImage(1), (FLOAT)vpixCenter(2) / (FLOAT)vpixImage(2)) * 2.0f;

  // Multiplied by 4 for integer rounding with eventual division by 4 back to get the scale down to 0.25;
  // also clamping log2 result to 0 to prevent negative shifts. Resulting stretch: 0.25, 0.5, 1.0, 2.0 ...
  const FLOAT fStretch = FLOAT(1UL << (ULONG)ClampDn(std::log2(fMinRatio * 4.0f), 0)) / 4.0f;
  const PIX pix8 = 8 * fStretch;

  // Calculate starting and ending pixels for each map quadrant
  const PIX pixStartX = vpixCenter(1) - vpixImage(1) * fStretch / 2;
  const PIX pixStartY = Max(PIX(vpixCenter(2) - vpixImage(2) * fStretch / 2), 0);

  const PIX2D vpixTexResolution(256 * fStretch, 256 * fStretch);
  const PIX2D pix1S = PIX2D(pixStartX, pixStartY); // Column/row 1 start pixel
  const PIX2D pix1E = pix1S + vpixTexResolution;   // Column/row 1 end pixel
  const PIX2D pix2S = pix1E;                       // Column/row 2 start pixel
  const PIX2D pix2E = pix2S + vpixTexResolution;   // Column/row 2 end pixel

  // Select arrays for the map type
  const PIX2D *aIconCoords = (_bMapTFE ? _aIconCoordsTFE : _aIconCoordsTSE);
  const PathDots_t *aPathDots = (_bMapTFE ? _aPathDotsTFE : _aPathDotsTSE);
  const INDEX (*aPathPrevNextLevels)[2] = (_bMapTFE ? _aPathBetweenLevelsTFE : _aPathBetweenLevelsTSE);

  // Render intro background
  if (ulLevelMask == 0x1 && _atoIcons[0].GetData() != NULL) {
    pdp->PutTexture(&_atoIcons[0], PIXaabbox2D(pix1S, pix2E), 0xFFFFFFFF);

  } else {
    // Render map background
    pdp->PutTexture(&_toMapBcgLU, PIXaabbox2D(PIX2D(pix1S(1), pix1S(2)), PIX2D(pix1E(1), pix1E(2))), 0xFFFFFFFF);
    pdp->PutTexture(&_toMapBcgRU, PIXaabbox2D(PIX2D(pix2S(1), pix1S(2)), PIX2D(pix2E(1), pix1E(2))), 0xFFFFFFFF);
    pdp->PutTexture(&_toMapBcgLD, PIXaabbox2D(PIX2D(pix1S(1), pix2S(2)), PIX2D(pix1E(1), pix2E(2))), 0xFFFFFFFF);
    pdp->PutTexture(&_toMapBcgRD, PIXaabbox2D(PIX2D(pix2S(1), pix2S(2)), PIX2D(pix2E(1), pix2E(2))), 0xFFFFFFFF);

    // Render map icons
    for (INDEX iIcon = 1; iIcon < _atoIcons.Count(); iIcon++) {
      // Skip level icon if the level isn't marked
      if (!(ulLevelMask & (1UL << iIcon))) continue;

      PIX2D vpixStart = pix1S;
      vpixStart(1) += aIconCoords[iIcon](1) * fStretch;
      vpixStart(2) += aIconCoords[iIcon](2) * fStretch;

      CTextureObject *pto = &_atoIcons[iIcon];
      const PIX pixW = ((CTextureData *)pto->GetData())->GetPixWidth() * fStretch;
      const PIX pixH = ((CTextureData *)pto->GetData())->GetPixHeight() * fStretch;

      pdp->PutTexture(pto, PIXaabbox2D(vpixStart, vpixStart + PIX2D(pixW, pixH)), 0xFFFFFFFF);
    }
  }
  
  // Render paths
  for (INDEX iPath = 0; ; iPath++) {
    const INDEX iPrevLevelBit = aPathPrevNextLevels[iPath][0];
    const INDEX iNextLevelBit = aPathPrevNextLevels[iPath][1];

    // Reached the end
    if (iPrevLevelBit == -1 || iNextLevelBit == -1) break;

    const bool bPrev = !!(ulLevelMask & (1UL << iPrevLevelBit));
    const bool bNext = !!(ulLevelMask & (1UL << iNextLevelBit));
    const bool bBeforeNext = !!(ulLevelMask & (1UL << (iNextLevelBit - 1)));

    // Draw paths between levels if both are present and there's a difference
    // of 1 level between them OR there's no level marked before the next one
    if (bPrev && bNext && (iNextLevelBit - iPrevLevelBit == 1 || !bBeforeNext)) {
      for (INDEX iDot = 0; iDot < 10; iDot++) {
        if (aPathDots[iPath][iDot](1) == -1 || aPathDots[iPath][iDot](2) == -1) break;

        PIX2D vpixDot = pix1S;
        vpixDot(1) += aPathDots[iPath][iDot](1) * fStretch;
        vpixDot(2) += aPathDots[iPath][iDot](2) * fStretch;

        const COLOR colPathDot = (_bMapTFE ? 0xFFFFFFFF : 0x000000FF);
        pdp->PutTexture(&_toPathDot, PIXaabbox2D(vpixDot, vpixDot + PIX2D(8 * fStretch, 8 * fStretch)), colPathDot);
      }
    }
  }

  if (pphi != NULL) {
    // Consistent font size
    const FLOAT fDisplayFontScale = 16.0f / (FLOAT)_pfdDisplayFont->GetHeight();

    pdp->SetFont(_pfdDisplayFont);
    pdp->SetTextScaling(fStretch * fDisplayFontScale);
    pdp->SetTextAspect(1.0f);
    
    PIX2D vpixTextOffset;
    COLOR colText;

    // TFE level loading
    if (_bMapTFE) {
      vpixTextOffset = PIX2D(116, 220);
      colText = 0xC88038FF;

    // TSE intro loading
    } else if (ulLevelMask == 0x1) {
      vpixTextOffset = PIX2D(200, 330);
      colText = 0x5C6A9AFF;

    // TSE level loading
    } else {
      vpixTextOffset = PIX2D(395, 403);
      colText = 0xC87832FF;
    }

    // [Cecil] FIXME: Doing "vpixTextOffset * fStretch" and other similar multiplications results in "PIX * PIX"
    // operations, which gets rid of the fraction in the stretch due to integer casting (0.25 and 0.5 become 0)
    PIX2D vpixText = vpixTextOffset;
    vpixText(1) *= fStretch;
    vpixText(2) *= fStretch;
    vpixText += pix1S;
    pdp->PutTextC(pphi->phi_strDescription, vpixText(1), vpixText(2), colText);

    for (INDEX iDot = 0; iDot < 16; ++iDot) {
      const bool bFillProgress = (iDot <= pphi->phi_fCompleted * 16);

      if (_bMapTFE) {
        PIX2D vpixDot(48 + iDot * 8, 249);
        vpixDot(1) *= fStretch;
        vpixDot(2) *= fStretch;
        vpixDot += pix1S;

        const COLOR colDot = (bFillProgress ? 0xFFFFFFFF : 0xFFFFFF40);
        pdp->PutTexture(&_toPathDot, PIXaabbox2D(vpixDot, vpixDot + PIX2D(pix8, pix8)), colDot);

      } else {
        PIX2D vpixDot((vpixTextOffset(1) - 68) + iDot * 8, vpixTextOffset(2) + 19);
        vpixDot(1) *= fStretch;
        vpixDot(2) *= fStretch;
        vpixDot += pix1S;

        const COLOR colDot = (bFillProgress ? colText : 0x00000040);
        pdp->PutTexture(&_toPathDot, PIXaabbox2D(vpixDot, vpixDot + PIX2D(pix8 + 2, pix8 + 2)), 0x000000FF);
        pdp->PutTexture(&_toPathDot, PIXaabbox2D(vpixDot, vpixDot + PIX2D(pix8,     pix8    )), colDot);
      }
    }
  }

  // [Cecil] Map has been rendered
  return true;
};
