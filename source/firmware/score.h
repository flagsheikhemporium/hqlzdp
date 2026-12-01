// free signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
// One bar per cue. A dot sustains. 0..9, a, b are diatonic steps from the key.
// Bits from the right are guitar 2, bass, kick and backbeat onsets.
// Phrasing and pitches are original. Full listening references in SIXTEEN.md.
typedef struct {char line[16]; unsigned short guitar,bass,kick,snare; unsigned char touch;} Cut;
static const Cut score[PL_STYLES][4]={
 { // Urbana
  {"3654.7.8.4..",0x0551,0x081,0x081,0x040,0}, // Never Meant
  {"7....68..9..",0x0549,0x041,0x001,0x040,1}, // The Summer Ends
  {"4.79.6.4872.",0x0A29,0x149,0x489,0x040,2}, // Honestly?
  {"9..7..4..6.4",0x0525,0x009,0x101,0x040,1}, // For Sure
 },
 { // Kansas City
  {"4.4.7..6..4.2.1.",0x5555,0x5151,0x4141,0x1010,3}, // Don't Hate Me
  {"7.9.b.9.7...4...",0x4555,0x1545,0x0545,0x1010,4}, // Coming Clean
  {"2...4.6.7.4..2..",0x5145,0x1111,0x1141,0x1010,2}, // Stay Gold, Ponyboy
  {"9.7.4...6.7...4.",0x1555,0x4545,0x4501,0x1010,3}, // Shorty
 },
 { // Champaign
  {"7..6.4..27.6..",0x1549,0x1449,0x0441,0x0410,2}, // A Dozen Roses
  {"4.7..9..7.6..4",0x1265,0x1245,0x1045,0x0440,3}, // Killing a Camera
  {"2..4..86.4..7.",0x0D29,0x0549,0x0909,0x0420,4}, // The New Nathan Detroits
  {"9...74..6..4..",0x1229,0x1441,0x0409,0x0440,0}, // First Day Back
 },
 { // Oak Park
  {"4.67..2.4..97...",0x0949,0x2149,0x0441,0x0100,4}, // Oh Messy Life
  {"7.9.4..6.7...4..",0x5525,0x1145,0x4541,0x1010,3}, // Little League
  {"2..7.64..2..6.4.",0x2951,0x0949,0x0909,0x1040,2}, // Puddle Splashers
  {"9.76...4..2..4..",0x5149,0x4941,0x4049,0x0810,2}, // Basil's Kite
 },
 { // Seattle
  {"0...4.....2.1...",0x1491,0x1411,0x0401,0x0100,5}, // In Circles
  {"4..4..7..6..4.2.",0x5551,0x5151,0x4141,0x1010,3}, // Seven
  {"7.....6.....4..2",0x1249,0x0201,0x0201,0x0100,1}, // Song About an Angel
  {"2.4...6.4..7..6.",0x4955,0x4941,0x4841,0x1010,4}, // 47
 },
 { // Austin
  {"7.....4..2..",0x0555,0x041,0x081,0x040,1}, // Parking Lot
  {"4.6.7..9..4.",0x0555,0x249,0x241,0x040,4}, // Gloria
  {"9....7..4.2.",0x0495,0x141,0x101,0x040,0}, // Silver
  {"2..4..7....6",0x0249,0x009,0x001,0x040,1}, // Unfinished
 },
 { // Milwaukee
  {"7.4.7..9..7.4...",0x5555,0x1145,0x4141,0x1010,3}, // Red & Blue Jeans
  {"4..2.46.7..4..2.",0x4949,0x4949,0x4149,0x1010,4}, // Is This Thing On?
  {"2.4.6.7...4..2..",0x5155,0x1541,0x0141,0x1010,2}, // Why Did Ever We Meet
  {"9...7.6...4.6...",0x4545,0x1105,0x0501,0x1010,0}, // Nothing Feels Good
 },
 { // Denver
  {"9...7..6..4...7.",0x5249,0x1241,0x0201,0x1010,1}, // November
  {"4..7.9..6...4.2.",0x5525,0x4151,0x4141,0x1010,2}, // Radio
  {"b......9..7.....",0x2489,0x0101,0x0001,0x0100,1}, // Fin
  {"2..4..7..6..4...",0x4991,0x1141,0x0841,0x1010,0}, // About Two Days
 },
 { // Westport
  {"2..4..7.6....2..",0x4991,0x5949,0x1841,0x1010,5}, // Fire Engine Red
  {"0...4.2..1..0..4",0x1549,0x3149,0x2149,0x0810,3}, // All of the Negatives
  {"7..6.4....6..7..",0x2925,0x0985,0x0905,0x1040,2}, // Radio Towers
  {"4.....2.....6..4",0x5129,0x1201,0x0201,0x0100,1}, // Sleeping off Summer
 },
 { // Madison
  {"4..6.7..9.7...4.",0x5225,0x69A5,0x2181,0x1010,2}, // Tinfoil
  {"7.9.b..9.7...6..",0x5545,0x5545,0x4541,0x1010,4}, // Breakfast of Champions
  {"2...6.7...9.7...",0x4929,0x4909,0x0901,0x0810,0}, // Planetary
  {"9..7..4.6..4..2.",0x1495,0x1515,0x1045,0x1010,3}, // New York, 1955
 },
 { // Chicago
  {"2.7..8.4..6.2.",0x1295,0x1489,0x0411,0x1080,2}, // This Life Cumulative
  {"7...4.6..2..4.",0x0949,0x0849,0x0841,0x0410,0}, // Gin & Platoni
  {"9.......7..6..",0x1221,0x0401,0x0001,0x0400,1}, // A Pale Orange
  {"4.7.6...9.7..4",0x1529,0x1445,0x1045,0x0440,2}, // God Bless America
 },
 { // Brooklyn
  {"7.6...4.2.4.6...",0x555D,0x5141,0x0409,0x0100,4}, // Back and to the Left
  {"4.7.9.7...6.4.2.",0x5555,0x5545,0x4541,0x1010,3}, // Johnny on the Spot
  {"0..2..4...2.1...",0x4949,0x1949,0x0941,0x0100,5}, // Nickel Wound
  {"2..4.67.4...2.4.",0x5155,0x5151,0x0151,0x1010,4}, // The Magic Bullet Theory
 },
 { // Berwyn
  {"7..6.4..2.4.",0x0555,0x011,0x001,0x010,1}, // The Sad Waltzes of Pietro Crespi
  {"4.67..2..4..",0x0599,0x111,0x101,0x010,0}, // Bad News
  {"2...4..7..6.",0x0B55,0x041,0x001,0x100,1}, // Places to Go
  {"9..7..6.4..2",0x0535,0x101,0x041,0x100,0}, // One of These Days
 },
 { // Logan Square
  {"4.7..9..7.6..4..",0x4995,0x2941,0x0941,0x1010,2}, // The Shaking of Leaves
  {"7..6..4..2.....4",0x5255,0x1101,0x0101,0x1010,1}, // No Good Before Noon
  {"9.76..4.7..6..4.",0x2549,0x2549,0x2149,0x1010,3}, // Spinning Thread
  {"2.4...7..9..7.4.",0x4991,0x1241,0x0241,0x1010,0}, // Logan Square
 },
 { // Wicker Park
  {"4.7..6.2.8..4.",0x1549,0x1489,0x0489,0x1020,2}, // Everyone Is My Friend
  {"7..9.4..6.7..2",0x1265,0x1145,0x1045,0x0420,0}, // Anyone Can Have a Good Time
  {"2...7..4.6..9.",0x2951,0x0849,0x0841,0x0410,1}, // I Want the Quiet Moments of a Party Girl
  {"9.74..2.6..74.",0x1459,0x1449,0x0449,0x1010,4}, // Holy Fucking Ghost
 },
 { // Elgin
  {"4.6.7..4..2.4...",0x5555,0x5555,0x4141,0x1010,3}, // Sixty-Eight
  {"7.7.6.4...2.4.6.",0x5155,0x4545,0x4541,0x1010,4}, // My Mess
  {"2...4.6.7.....4.",0x4949,0x1141,0x0141,0x1010,0}, // Please Come Home
  {"9.7..6...4.6..7.",0x5545,0x5145,0x4145,0x1010,2}, // Disappear
 },
};
