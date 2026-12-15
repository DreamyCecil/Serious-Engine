/* Copyright (c) 2026 Dreamy Cecil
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

#include <array>

// Array of path dots
using PathDots_t = std::array<PIX2D, 10>;

// Whether the current map is for The First Encounter
extern bool _bMapTFE;

// Determine map type from level name (true = TFE; false = TSE)
bool ScanLevelName(const CTString &strLevelName);

// Determine map type from level name and return its index (true = TFE; false = TSE)
bool ScanLevelName(INDEX &iLevel, const CTString &strLevelName);

// The First Encounter
static constexpr PIX2D _aIconCoordsTFE[] = {
  {  0,   0}, // 00: (No intro in TFE)
  {175, 404}, // 01: Hatshepsut
  { 60, 381}, // 02: Sand Canyon
  { 50, 300}, // 03: Tomb Of Ramses
  {171, 304}, // 04: Valley Of The Kings
  {190, 225}, // 05: Moon Mountains
  {303, 305}, // 06: Oasis
  {361, 296}, // 07: Dunes
  {362, 222}, // 08: Suburbs
  {321, 211}, // 09: Sewers
  {316, 156}, // 10: Metropolis
  {194, 157}, // 11: Alley Of The Sphinxes
  {160, 111}, // 12: Karnak
  {167,  61}, // 13: Luxor
  { 50,  53}, // 14: Sacred Yards
  {185,   0}, // 15: The Great Pyramid
};

static constexpr INDEX _aPathBetweenLevelsTFE[][2] = {
  { 0,  1}, // (No intro in TFE) -> Hatshepsut
  { 1,  2},
  { 2,  3},
  { 3,  4},
  { 4,  5}, // Valley Of The Kings -> Moon Mountains
  { 4,  6}, // Valley Of The Kings -> Oasis
  { 5,  6}, // Moon Mountains -> Oasis
  { 6,  7},
  { 7,  8},
  { 8,  9},
  { 9, 10},
  {10, 11},
  {11, 12},
  {12, 13},
  {13, 14}, // Luxor -> Sacred Yards
  {14, 15}, // Sacred Yards -> The Great Pyramid
  {13, 15}, // Luxor -> The Great Pyramid
  {-1, -1}, // End
};

static constexpr PathDots_t _aPathDotsTFE[] = {
  // 00: (No intro in TFE)
  { PIX2D{-1,-1}, },

  // 01: Hatshepsut - Sand Canyon
  { PIX2D{207,435}, {196,440}, {184,444}, {172,443}, {162,439}, {156,432}, {-1,-1}, },

  // 02: Sand Canyon - Tomb Of Ramses
  { PIX2D{115,388}, {121,382}, {128,377}, {136,371}, {-1,-1}, },

  // 03: Tomb Of Ramses - Valley Of The Kings
  { PIX2D{148,368}, {159,370}, {169,374}, {177,379}, {187,381}, {200,380}, {211,376}, {-1,-1}, },

  // 04: Valley Of The Kings - Moon Mountains
  { PIX2D{273,339}, {276,331}, {278,322}, {280,313}, {279,305}, {273,298}, {266,293}, {260,288}, {-1,-1}, },

  // 05: Valley Of The Kings - Oasis
  { PIX2D{288,360}, {295,355}, {302,360}, {310,364}, {319,367}, {328,368}, {-1,-1}, },

  // 06: Moon Mountains - Oasis
  { PIX2D{294,279}, {302,282}, {310,287}, {316,294}, {320,302}, {323,310}, {327,318}, {332,326}, {337,333}, {-1,-1}, },

  // 07: Oasis - Dunes
  { PIX2D{384,360}, {394,358}, {405,353}, {414,347}, {421,339}, {426,329}, {-1,-1}, },

  // 08: Dunes - Suburbs
  { PIX2D{439,305}, {434,300}, {429,293}, {-1,-1}, },

  // 09: Suburbs - Sewers
  { PIX2D{403,250}, {402,244}, {401,238}, {398,232}, {-1,-1}, },

  // 10: Sewers - Metropolis
  { PIX2D{372,266}, {371,221}, {370,216}, {-1,-1}, },

  // 11: Metropolis - Alley Of The Sphinxes
  { PIX2D{317,211}, {310,215}, {302,219}, {293,222}, {283,222}, {273,221}, {265,218}, {-1,-1}, },

  // 12: Alley Of The Sphinxes - Karnak
  { PIX2D{260,189}, {259,181}, {255,174}, {249,168}, {241,165}, {233,164}, {-1,-1}, },

  // 13: Karnak - Luxor
  { PIX2D{228,143}, {228,136}, {226,129}, {221,123}, {-1,-1}, },

  // 14: Luxor - Sacred Yards
  { PIX2D{175,101}, {169,106}, {162,111}, {154,113}, {145,113}, {136,112}, {-1,-1}, },

  // 15: Sacred Yards - The Great Pyramid
  { PIX2D{126,59}, {134,55}, {142,52}, {151,49}, {160,47}, {170,47}, {179,48}, {188,51}, {-1,-1}, },

  // 16: Luxor - The Great Pyramid
  { PIX2D{212,71}, {217,66}, {225,63}, {234,63}, {244,63}, {253,62}, {261,59}, {-1,-1}, },
};

// The Second Encounter
static constexpr PIX2D _aIconCoordsTSE[] = {
  {  0,   0}, // 00: In the last episode
  {168, 351}, // 01: Sierra de Chiapas
  { 42, 345}, // 02: Valley of the Jaguar
  { 41, 263}, // 03: The City of the Gods
  {113, 300}, // 04: Serpent Yards
  {334, 328}, // 05: The Pit
  {371, 187}, // 06: Ziggurat
  {265, 111}, // 07: The Elephant Atrium
  {119, 172}, // 08: Courtyards of Gilgamesh
  {  0, 145}, // 09: Tower of Babel
  { 90,  30}, // 10: The Citadel
  {171,  11}, // 11: Land of the Damned
  {376,   0}, // 12: The Grand Cathedral
};

static constexpr INDEX _aPathBetweenLevelsTSE[][2] = {
  { 0,  1}, // In the last episode -> Sierra de Chiapas
  { 1,  2},
  { 2,  3},
  { 3,  4},
  { 4,  5},
  { 5,  6},
  { 6,  7},
  { 7,  8},
  { 8,  9},
  { 9, 10},
  {10, 11},
  {11, 12},
  {-1, -1}, // End
};

static constexpr PathDots_t _aPathDotsTSE[] = {
  // 00: In the last episode
  { PIX2D{-1,-1}, },

  // 01: Sierra de Chiapas - Valley of the Jaguar
  { PIX2D{211,440}, {193,447}, {175,444}, {163,434}, {152,423}, {139,418}, {-1,-1}, },

  // 02: Valley of the Jaguar - The City of the Gods
  { PIX2D{100,372}, {102,363}, {108,354}, {113,345}, {106,338}, {-1,-1}, },

  // 03: The City of the Gods - Serpent Yards
  { PIX2D{153,337}, {166,341}, {180,346}, {194,342}, {207,337}, {-1,-1}, },

  // 04: Serpent Yards - The Pit
  { PIX2D{279,339}, {287,347}, {296,352}, {307,365}, {321,367}, {335,362}, {-1,-1}, },

  // 05: The Pit - Ziggurat
  { PIX2D{-1,-1}, },

  // 06: Ziggurat - The Elephant Atrium
  { PIX2D{412,285}, {396,282}, {383,273}, {368,266}, {354,264}, {-1,-1}, },

  // 07: The Elephant Atrium - Courtyards of Gilgamesh
  { PIX2D{276,255}, {262,258}, {248,253}, {235,245}, {222,240}, {-1,-1}, },

  // 08: Courtyards of Gilgamesh - Tower of Babel
  { PIX2D{152,245}, {136,248}, {118,253}, {100,251}, {85,246}, {69,243}, {-1,-1}, },

  // 09: Tower of Babel - The Citadel
  { PIX2D{-1,-1}, },

  // 10: The Citadel - Land of the Damned
  { PIX2D{190,130}, {204,126}, {215,119}, {232,116}, {241,107}, {-1,-1}, },

  // 11: Land of the Damned - The Grand Cathedral
  { PIX2D{330,108}, {341,117}, {353,126}, {364,136}, {377,146}, {395,147}, {-1,-1}, },
};
