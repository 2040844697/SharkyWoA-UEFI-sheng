// SPDX-License-Identifier: MIT
// SharkyBootMenu.h — Portable, zero-float, zero-heap full-screen 32-bit GOP
// framebuffer renderer for Xiaomi Pad 6S Pro 12.4 (sheng / SM8550, 3048x2032).
//
// Design: "Starlight Astral Glass" Left-Docked Editorial Boot Menu
//   - High-resolution IGN-dithered RGB565 starry-night wallpaper
//     (SharkyBootMenuBg.h, 1016x677 = 1/3 native 3K) with integer Q8.8 bilinear
//     aspect-cover upscaling.
//   - Asymmetric left-aligned UI column (~32% width) anchored inside the deep
//     starry-sky negative space, leaving the right ~64% artwork unobstructed.
//   - Real-time 8-tap isotropic frosted-glass cards with deep cosmic indigo
//     tint, Starlight Cyan (#7CE6FF) -> Astral Violet (#A68CFF) -> Orchid
//     (#DE98F5) SDF gradient selection borders, soft astral outer halo, and
//     warm starlight-gold (#FFE89C) 4-point sparkle accents.
//   - Unified segmented frosted-glass utility capsule (Fastboot | Power Off,
//     plus Toggle Default when >=2 OSes are present).
//   - Zero-flicker 10Hz circular SDF countdown ring with cyan-to-violet sweep
//     arc and bit-for-bit dirty-rect parity.
//   - 100% pure-black framebuffer clear (0x00000000) before OS handoff.
#ifndef SHARKY_BOOT_MENU_H
#define SHARKY_BOOT_MENU_H

#include "SharkyBootMenuFont.h"
#include "SharkyBootMenuBg.h"

#define SHARKY_MENU_ITEM_COUNT  2u  /* Legacy default count */
#define SHARKY_MENU_MAX_ITEMS   8u  /* Up to 5 primary OSes + 3 utility pills */
#define SHARKY_MENU_LABEL_MAX   64u /* Null-terminated UTF-8 display label */
#define SHARKY_MENU_SUB_MAX     80u /* Null-terminated UTF-8 subtitle */
#define SHARKY_MENU_TEXT_MAX    128u
#define SHARKY_MENU_REF_HEIGHT  2032u

/* Starlight Astral Glass palette (0x00RRGGBB) */
#define SHARKY_COL_CANVAS       0x080C1Cu
#define SHARKY_COL_EYEBROW      0xB6C6EEu
#define SHARKY_COL_TITLE        0xF6F9FFu
#define SHARKY_COL_HW_TX        0xA4B2DAu
#define SHARKY_COL_CARD_SEL_TX  0xFFFFFFu
#define SHARKY_COL_CARD_SEL_SUB 0xBECEF4u
#define SHARKY_COL_CARD_UNS_TX  0xE4EAF8u
#define SHARKY_COL_CARD_UNS_SUB 0x96A4CCu
#define SHARKY_COL_CYAN         0x7CE6FFu
#define SHARKY_COL_VIOLET       0xA68CFFu
#define SHARKY_COL_ORCHID       0xDE98F5u
#define SHARKY_COL_GOLD_CORE    0xFFE89Cu
#define SHARKY_COL_GOLD_GLOW    0xFFC660u
#define SHARKY_COL_ACCENT       0x7CE6FFu
#define SHARKY_COL_ACCENT_WIN   0x7CE6FFu
#define SHARKY_COL_ACCENT_MAC   0xE4E8F8u
#define SHARKY_COL_ACCENT_HYP   0xFF7B38u
#define SHARKY_COL_ACCENT_LNX   0x54E6B0u
#define SHARKY_COL_ACCENT_FB    0x9CE8FFu
#define SHARKY_COL_ACCENT_DEF   0xC8B6FFu
#define SHARKY_COL_ACCENT_PWR   0xD8DDF4u
#define SHARKY_COL_HINT_TX      0xB0BEE4u
#define SHARKY_COL_STATUS_TX    0xEEF4FFu
#define SHARKY_COL_STATUS_MUTED 0xA4B2DAu
#define SHARKY_COL_STATUS_OK    0xB8F5DEu
#define SHARKY_COL_STATUS_WARN  0xFCA5A5u

typedef enum {
  SharkyPixelBgrx = 0, /* EFI PixelBlueGreenRedReserved8BitPerColor: LE 0x00RRGGBB */
  SharkyPixelRgbx = 1  /* EFI PixelRedGreenBlueReserved8BitPerColor: LE 0x00BBGGRR */
} SHARKY_PIXEL_FORMAT;

typedef enum {
  SharkyIconGeneric  = 0,
  SharkyIconWindows  = 1,
  SharkyIconHyperOs  = 2,
  SharkyIconLinux    = 3,
  SharkyIconFastboot = 4,
  SharkyIconDefault  = 5,
  SharkyIconPower    = 6,
  SharkyIconMacOs    = 7
} SHARKY_ICON_KIND;

typedef enum {
  SharkyRolePrimary = 0, /* Primary OS card */
  SharkyRoleUtility = 1  /* Utility segment inside bottom capsule */
} SHARKY_ITEM_ROLE;

typedef struct {
  sharky_u32         *Pixels;
  sharky_u32          Width;
  sharky_u32          Height;
  sharky_u32          Stride; /* PixelsPerScanLine (>= Width) */
  SHARKY_PIXEL_FORMAT Format;
} SHARKY_FB;

typedef struct {
  sharky_i32 X;
  sharky_i32 Y;
  sharky_i32 W;
  sharky_i32 H;
} SHARKY_RECT;

typedef struct {
  char             Label[SHARKY_MENU_LABEL_MAX];
  char             Subtitle[SHARKY_MENU_SUB_MAX];
  SHARKY_ICON_KIND Icon;
  SHARKY_ITEM_ROLE Role;
  sharky_u32       AccentHex;  /* 0 = auto from Icon */
  sharky_u8        Shortcut;   /* '1'..'6' or 0 for none */
} SHARKY_MENU_ENTRY_DESC;

typedef struct {
  sharky_u32             LangEn;        /* 0 = zh-CN, 1 = en-US */
  char                   Eyebrow[48];   /* e.g. "小米平板 6S Pro" */
  char                   ClockText[16]; /* Optional "HH:MM" RTC clock */
  char                   Title[SHARKY_MENU_TEXT_MAX];
  char                   HwInfo[SHARKY_MENU_TEXT_MAX];
  char                   FooterHint[SHARKY_MENU_TEXT_MAX];
  sharky_u32             ItemCount;
  SHARKY_MENU_ENTRY_DESC Items[SHARKY_MENU_MAX_ITEMS];
} SHARKY_MENU_SPEC;

typedef struct {
  sharky_u32  ScaleNum;
  sharky_u32  ScaleDen;
  sharky_u32  ItemCount;
  sharky_u32  PrimaryCount;
  sharky_u32  UtilityCount;
  sharky_u32  LangEn;
  SHARKY_MENU_SPEC Spec;
  sharky_i32  ColX;
  sharky_i32  ColW;
  sharky_i32  EyebrowCenterY;
  SHARKY_RECT TitleRect;
  sharky_i32  AccentLineY;
  SHARKY_RECT HwPillRect;
  SHARKY_RECT CardRect[SHARKY_MENU_MAX_ITEMS];
  SHARKY_RECT UtilCapsuleRect;
  SHARKY_RECT CardsBounds;
  SHARKY_RECT StatusBounds;
  sharky_i32  FooterCenterY;
  sharky_i32  CardRadius256;
  sharky_i32  BorderWidth256;
  sharky_i32  BorderSelWidth256;
  sharky_i32  GlowPadPx;
} SHARKY_MENU_LAYOUT;

/* ---------- String & UTF-8 helpers ---------- */

static inline void
SharkyCopyUtf8 (char *Dst, sharky_u32 DstCap, const char *Src)
{
  if (Dst == NULL || DstCap == 0u) { return; }
  sharky_u32 i = 0u;
  if (Src != NULL) {
    while (Src[i] != '\0' && i + 1u < DstCap) {
      sharky_u8 Ch = (sharky_u8)Src[i];
      Dst[i] = (Ch >= 0x20u && Ch != 0x7Fu) ? (char)Ch : ' ';
      i++;
    }
    while (i > 0u && (((sharky_u8)Dst[i - 1u] & 0xC0u) == 0x80u || ((sharky_u8)Dst[i - 1u] >= 0xC0u))) {
      sharky_u8 Prev = (sharky_u8)Dst[i - 1u];
      if (Prev >= 0xC0u) {
        i--;
        break;
      }
      sharky_u32 SeqStart = i - 1u;
      while (SeqStart > 0u && ((sharky_u8)Dst[SeqStart] & 0xC0u) == 0x80u) {
        SeqStart--;
      }
      sharky_u8 Lead = (sharky_u8)Dst[SeqStart];
      sharky_u32 Need = 1u;
      if ((Lead & 0xE0u) == 0xC0u)      { Need = 2u; }
      else if ((Lead & 0xF0u) == 0xE0u) { Need = 3u; }
      else if ((Lead & 0xF8u) == 0xF0u) { Need = 4u; }
      if (i - SeqStart < Need) {
        i = SeqStart;
      }
      break;
    }
  }
  Dst[i] = '\0';
}

static inline void
SharkyCopyLabel (char *Dst, sharky_u32 DstCap, const char *Src)
{
  SharkyCopyUtf8 (Dst, DstCap, Src);
}

static inline sharky_u32
SharkyNextUtf8 (const char *S, sharky_u32 *Pos)
{
  sharky_u32 i = *Pos;
  sharky_u8 B0 = (sharky_u8)S[i];
  if (B0 == 0u) { return 0u; }
  if (B0 < 0x80u) {
    *Pos = i + 1u;
    return (sharky_u32)B0;
  }
  if ((B0 & 0xE0u) == 0xC0u && S[i + 1u] != '\0') {
    sharky_u8 B1 = (sharky_u8)S[i + 1u];
    if ((B1 & 0xC0u) == 0x80u) {
      *Pos = i + 2u;
      return (((sharky_u32)(B0 & 0x1Fu)) << 6) | (sharky_u32)(B1 & 0x3Fu);
    }
  } else if ((B0 & 0xF0u) == 0xE0u && S[i + 1u] != '\0' && S[i + 2u] != '\0') {
    sharky_u8 B1 = (sharky_u8)S[i + 1u];
    sharky_u8 B2 = (sharky_u8)S[i + 2u];
    if ((B1 & 0xC0u) == 0x80u && (B2 & 0xC0u) == 0x80u) {
      *Pos = i + 3u;
      return (((sharky_u32)(B0 & 0x0Fu)) << 12) | (((sharky_u32)(B1 & 0x3Fu)) << 6) | (sharky_u32)(B2 & 0x3Fu);
    }
  } else if ((B0 & 0xF8u) == 0xF0u && S[i + 1u] != '\0' && S[i + 2u] != '\0' && S[i + 3u] != '\0') {
    sharky_u8 B1 = (sharky_u8)S[i + 1u];
    sharky_u8 B2 = (sharky_u8)S[i + 2u];
    sharky_u8 B3 = (sharky_u8)S[i + 3u];
    if ((B1 & 0xC0u) == 0x80u && (B2 & 0xC0u) == 0x80u && (B3 & 0xC0u) == 0x80u) {
      *Pos = i + 4u;
      return (((sharky_u32)(B0 & 0x07u)) << 18) | (((sharky_u32)(B1 & 0x3Fu)) << 12) |
             (((sharky_u32)(B2 & 0x3Fu)) << 6) | (sharky_u32)(B3 & 0x3Fu);
    }
  }
  *Pos = i + 1u;
  return (sharky_u32)'?';
}

/* ---------- Pixel / Math / Trig / SDF primitives ---------- */

static inline sharky_u32
SharkyPackRgb (SHARKY_PIXEL_FORMAT Fmt, sharky_u8 R, sharky_u8 G, sharky_u8 B)
{
  if (Fmt == SharkyPixelRgbx) {
    return ((sharky_u32)B << 16) | ((sharky_u32)G << 8) | (sharky_u32)R;
  }
  return ((sharky_u32)R << 16) | ((sharky_u32)G << 8) | (sharky_u32)B;
}

static inline sharky_u32
SharkyPackHex (SHARKY_PIXEL_FORMAT Fmt, sharky_u32 RgbHex)
{
  sharky_u8 R = (sharky_u8)((RgbHex >> 16) & 0xFFu);
  sharky_u8 G = (sharky_u8)((RgbHex >> 8) & 0xFFu);
  sharky_u8 B = (sharky_u8)(RgbHex & 0xFFu);
  return SharkyPackRgb (Fmt, R, G, B);
}

static inline void
SharkyUnpackPixel (SHARKY_PIXEL_FORMAT Fmt, sharky_u32 Px, sharky_u8 *R, sharky_u8 *G, sharky_u8 *B)
{
  if (Fmt == SharkyPixelRgbx) {
    *R = (sharky_u8)(Px & 0xFFu);
    *G = (sharky_u8)((Px >> 8) & 0xFFu);
    *B = (sharky_u8)((Px >> 16) & 0xFFu);
  } else {
    *R = (sharky_u8)((Px >> 16) & 0xFFu);
    *G = (sharky_u8)((Px >> 8) & 0xFFu);
    *B = (sharky_u8)(Px & 0xFFu);
  }
}

static inline sharky_u32
SharkyBlendRgb (SHARKY_PIXEL_FORMAT Fmt, sharky_u32 BgPx, sharky_u32 FgHex, sharky_u32 Alpha255)
{
  if (Alpha255 == 0u) { return BgPx; }
  if (Alpha255 >= 255u) { return SharkyPackHex (Fmt, FgHex); }
  sharky_u8 Br, Bg, Bb;
  SharkyUnpackPixel (Fmt, BgPx, &Br, &Bg, &Bb);
  sharky_u32 Fr = (FgHex >> 16) & 0xFFu;
  sharky_u32 Fg = (FgHex >> 8) & 0xFFu;
  sharky_u32 Fb = FgHex & 0xFFu;
  sharky_u32 Inv = 255u - Alpha255;
  sharky_u8 Or = (sharky_u8)((Fr * Alpha255 + (sharky_u32)Br * Inv + 127u) / 255u);
  sharky_u8 Og = (sharky_u8)((Fg * Alpha255 + (sharky_u32)Bg * Inv + 127u) / 255u);
  sharky_u8 Ob = (sharky_u8)((Fb * Alpha255 + (sharky_u32)Bb * Inv + 127u) / 255u);
  return SharkyPackRgb (Fmt, Or, Og, Ob);
}

static inline sharky_u32
SharkyMixHex (sharky_u32 BaseHex, sharky_u32 TintHex, sharky_u32 TintAlpha255)
{
  if (TintAlpha255 == 0u) { return BaseHex; }
  if (TintAlpha255 >= 255u) { return TintHex; }
  sharky_u32 Br = (BaseHex >> 16) & 0xFFu;
  sharky_u32 Bg = (BaseHex >> 8) & 0xFFu;
  sharky_u32 Bb = BaseHex & 0xFFu;
  sharky_u32 Tr = (TintHex >> 16) & 0xFFu;
  sharky_u32 Tg = (TintHex >> 8) & 0xFFu;
  sharky_u32 Tb = TintHex & 0xFFu;
  sharky_u32 Inv = 255u - TintAlpha255;
  sharky_u32 Or = (Tr * TintAlpha255 + Br * Inv + 127u) / 255u;
  sharky_u32 Og = (Tg * TintAlpha255 + Bg * Inv + 127u) / 255u;
  sharky_u32 Ob = (Tb * TintAlpha255 + Bb * Inv + 127u) / 255u;
  return (Or << 16) | (Og << 8) | Ob;
}

/* Smooth 3-stop Astral gradient: Starlight Cyan -> Astral Violet -> Orchid Pink (Pos255 in 0..255). */
static inline sharky_u32
SharkyAstralGradHex (sharky_u32 Pos255)
{
  if (Pos255 <= 127u) {
    return SharkyMixHex (SHARKY_COL_CYAN, SHARKY_COL_VIOLET, (Pos255 * 255u) / 127u);
  }
  if (Pos255 > 255u) { Pos255 = 255u; }
  return SharkyMixHex (SHARKY_COL_VIOLET, SHARKY_COL_ORCHID, ((Pos255 - 127u) * 255u) / 128u);
}

static inline sharky_u32
SharkyUnpackRgb565 (sharky_u16 P)
{
  sharky_u32 R = (sharky_u32)((P >> 11) & 0x1Fu);
  sharky_u32 G = (sharky_u32)((P >> 5)  & 0x3Fu);
  sharky_u32 B = (sharky_u32)(P         & 0x1Fu);
  R = (R << 3) | (R >> 2);
  G = (G << 2) | (G >> 4);
  B = (B << 3) | (B >> 2);
  return (R << 16) | (G << 8) | B;
}

static inline sharky_u64
SharkyISqrt64 (sharky_u64 N)
{
  sharky_u64 Res = 0u;
  sharky_u64 Bit = 1ULL << 62;
  while (Bit > N) { Bit >>= 2; }
  while (Bit != 0u) {
    if (N >= Res + Bit) {
      N -= Res + Bit;
      Res = (Res >> 1) + Bit;
    } else {
      Res >>= 1;
    }
    Bit >>= 2;
  }
  return Res;
}

static inline sharky_i32
SharkyScaleI32 (sharky_i32 Val, sharky_u32 Num, sharky_u32 Den)
{
  if (Num == Den) { return Val; }
  sharky_i64 Prod = (sharky_i64)Val * (sharky_i64)Num;
  if (Prod >= 0) {
    return (sharky_i32)((Prod + (sharky_i64)(Den / 2u)) / (sharky_i64)Den);
  }
  return (sharky_i32)((Prod - (sharky_i64)(Den / 2u)) / (sharky_i64)Den);
}

static inline sharky_i32
SharkyClampCov255 (sharky_i64 Dist256)
{
  sharky_i64 Cov = 128 - Dist256;
  if (Cov <= 0) { return 0; }
  if (Cov >= 256) { return 255; }
  return (sharky_i32)((Cov * 255 + 128) >> 8);
}

static inline sharky_i64
SharkyRoundedRectSdf256 (
  sharky_i32 Px,
  sharky_i32 Py,
  sharky_i64 Cx256,
  sharky_i64 Cy256,
  sharky_i64 Hx256,
  sharky_i64 Hy256,
  sharky_i64 R256
  )
{
  sharky_i64 X256 = (sharky_i64)Px * 256 + 128;
  sharky_i64 Y256 = (sharky_i64)Py * 256 + 128;
  sharky_i64 Dx = X256 - Cx256;
  sharky_i64 Dy = Y256 - Cy256;
  if (Dx < 0) { Dx = -Dx; }
  if (Dy < 0) { Dy = -Dy; }
  if (R256 > Hx256) { R256 = Hx256; }
  if (R256 > Hy256) { R256 = Hy256; }
  sharky_i64 Qx = Dx - (Hx256 - R256);
  sharky_i64 Qy = Dy - (Hy256 - R256);
  if (Qx > 0 && Qy > 0) {
    sharky_u64 Sq = (sharky_u64)Qx * (sharky_u64)Qx + (sharky_u64)Qy * (sharky_u64)Qy;
    return (sharky_i64)SharkyISqrt64 (Sq) - R256;
  }
  return ((Qx > Qy) ? Qx : Qy) - R256;
}

static inline sharky_i64
SharkySegmentSdf256 (
  sharky_i64 Px256,
  sharky_i64 Py256,
  sharky_i64 Ax256,
  sharky_i64 Ay256,
  sharky_i64 Bx256,
  sharky_i64 By256
  )
{
  sharky_i64 Pax = Px256 - Ax256;
  sharky_i64 Pay = Py256 - Ay256;
  sharky_i64 Bax = Bx256 - Ax256;
  sharky_i64 Bay = By256 - Ay256;
  sharky_i64 Den = Bax * Bax + Bay * Bay;
  sharky_i64 H1024 = 0;
  if (Den > 0) {
    sharky_i64 Dot = Pax * Bax + Pay * Bay;
    if (Dot <= 0)        { H1024 = 0; }
    else if (Dot >= Den) { H1024 = 1024; }
    else                 { H1024 = (Dot * 1024) / Den; }
  }
  sharky_i64 Dx = Pax - (Bax * H1024) / 1024;
  sharky_i64 Dy = Pay - (Bay * H1024) / 1024;
  sharky_u64 Sq = (sharky_u64)(Dx * Dx) + (sharky_u64)(Dy * Dy);
  return (sharky_i64)SharkyISqrt64 (Sq);
}

static inline sharky_u32
SharkyAngleCw1000 (sharky_i64 Dx, sharky_i64 Dy)
{
  static const sharky_u8 kAtanOct[65] = {
      0u,   2u,   5u,   7u,  10u,  12u,  15u,  17u,  20u,  22u,  25u,  27u,  29u,  32u,  34u,  37u,
     39u,  41u,  44u,  46u,  48u,  50u,  53u,  55u,  57u,  59u,  61u,  64u,  66u,  68u,  70u,  72u,
     74u,  76u,  78u,  80u,  82u,  83u,  85u,  87u,  89u,  91u,  92u,  94u,  96u,  98u,  99u, 101u,
    102u, 104u, 105u, 107u, 108u, 110u, 111u, 113u, 114u, 116u, 117u, 118u, 120u, 121u, 122u, 124u,
    125u
  };
  sharky_i64 Ux = Dx;
  sharky_i64 Uy = -Dy;
  sharky_i64 Ax = (Ux < 0) ? -Ux : Ux;
  sharky_i64 Ay = (Uy < 0) ? -Uy : Uy;
  if (Ax == 0 && Ay == 0) { return 0u; }
  sharky_u32 OctAngle;
  if (Ax <= Ay) {
    sharky_u32 Idx = (sharky_u32)((Ax * 64 + (Ay / 2)) / Ay);
    if (Idx > 64u) { Idx = 64u; }
    OctAngle = kAtanOct[Idx];
  } else {
    sharky_u32 Idx = (sharky_u32)((Ay * 64 + (Ax / 2)) / Ax);
    if (Idx > 64u) { Idx = 64u; }
    OctAngle = 250u - (sharky_u32)kAtanOct[Idx];
  }
  if (Ux >= 0 && Uy >= 0) { return OctAngle; }
  if (Ux >= 0 && Uy < 0)  { return 500u - OctAngle; }
  if (Ux < 0  && Uy < 0)  { return 500u + OctAngle; }
  return (OctAngle == 0u) ? 0u : (1000u - OctAngle);
}

static inline sharky_i32
SharkySin1000Q10 (sharky_u32 Angle1000)
{
  static const sharky_u16 kSinQ[33] = {
       0u,   50u,  100u,  150u,  200u,  249u,  297u,  345u,
     392u,  438u,  483u,  526u,  569u,  610u,  650u,  688u,
     724u,  759u,  792u,  822u,  851u,  878u,  903u,  926u,
     946u,  964u,  980u,  994u, 1004u, 1013u, 1019u, 1023u,
    1024u
  };
  sharky_u32 A = Angle1000 % 1000u;
  sharky_i32 Sign = 1;
  if (A >= 500u) { A -= 500u; Sign = -1; }
  if (A > 250u)  { A = 500u - A; }
  sharky_u32 Scaled = A * 32u;
  sharky_u32 Idx = Scaled / 250u;
  sharky_u32 Rem = Scaled % 250u;
  if (Idx >= 32u) { return Sign * 1024; }
  sharky_i32 V0 = (sharky_i32)kSinQ[Idx];
  sharky_i32 V1 = (sharky_i32)kSinQ[Idx + 1u];
  return Sign * (V0 + (sharky_i32)(((V1 - V0) * (sharky_i32)Rem + 125) / 250));
}

static inline sharky_i32
SharkyCos1000Q10 (sharky_u32 Angle1000)
{
  return SharkySin1000Q10 ((Angle1000 + 250u) % 1000u);
}

/* ---------- Starlight Wallpaper Sampling & 8-Tap Frosted-Glass Blur ---------- */

static inline void
SharkyMapBgCoord256 (
  sharky_u32  FbW,
  sharky_u32  FbH,
  sharky_i32  Px,
  sharky_i32  Py,
  sharky_i32 *OutX256,
  sharky_i32 *OutY256
  )
{
  sharky_i64 MaxX = (sharky_i64)(SHARKY_BG_WIDTH  - 1u) * 256;
  sharky_i64 MaxY = (sharky_i64)(SHARKY_BG_HEIGHT - 1u) * 256;
  if (FbW <= 1u || FbH <= 1u) {
    *OutX256 = 0; *OutY256 = 0; return;
  }
  sharky_i64 U256, V256;
  if ((sharky_u64)FbW * (sharky_u64)SHARKY_BG_HEIGHT >= (sharky_u64)FbH * (sharky_u64)SHARKY_BG_WIDTH) {
    sharky_i64 SpanY = (MaxX * (sharky_i64)FbH) / (sharky_i64)FbW;
    if (SpanY > MaxY) { SpanY = MaxY; }
    sharky_i64 OffY = (MaxY - SpanY) / 2;
    U256 = ((sharky_i64)Px * MaxX) / (sharky_i64)(FbW - 1u);
    V256 = OffY + ((sharky_i64)Py * SpanY) / (sharky_i64)(FbH - 1u);
  } else {
    sharky_i64 SpanX = (MaxY * (sharky_i64)FbW) / (sharky_i64)FbH;
    if (SpanX > MaxX) { SpanX = MaxX; }
    sharky_i64 OffX = (MaxX - SpanX) / 2;
    U256 = OffX + ((sharky_i64)Px * SpanX) / (sharky_i64)(FbW - 1u);
    V256 = ((sharky_i64)Py * MaxY) / (sharky_i64)(FbH - 1u);
  }
  if (U256 < 0)    { U256 = 0; }
  if (U256 > MaxX) { U256 = MaxX; }
  if (V256 < 0)    { V256 = 0; }
  if (V256 > MaxY) { V256 = MaxY; }
  *OutX256 = (sharky_i32)U256;
  *OutY256 = (sharky_i32)V256;
}

static inline sharky_u32
SharkySampleBgBilinear256 (sharky_i32 U256, sharky_i32 V256)
{
  sharky_i32 MaxX = (sharky_i32)((SHARKY_BG_WIDTH  - 1u) * 256u);
  sharky_i32 MaxY = (sharky_i32)((SHARKY_BG_HEIGHT - 1u) * 256u);
  if (U256 < 0)    { U256 = 0; }
  if (U256 > MaxX) { U256 = MaxX; }
  if (V256 < 0)    { V256 = 0; }
  if (V256 > MaxY) { V256 = MaxY; }

  sharky_u32 X0 = (sharky_u32)U256 >> 8;
  sharky_u32 Y0 = (sharky_u32)V256 >> 8;
  sharky_u32 X1 = (X0 + 1u < SHARKY_BG_WIDTH)  ? (X0 + 1u) : (SHARKY_BG_WIDTH  - 1u);
  sharky_u32 Y1 = (Y0 + 1u < SHARKY_BG_HEIGHT) ? (Y0 + 1u) : (SHARKY_BG_HEIGHT - 1u);
  sharky_u32 Fx = (sharky_u32)U256 & 0xFFu;
  sharky_u32 Fy = (sharky_u32)V256 & 0xFFu;
  sharky_u32 Ix = 256u - Fx;
  sharky_u32 Iy = 256u - Fy;

  sharky_u32 Row0 = Y0 * SHARKY_BG_WIDTH;
  sharky_u32 Row1 = Y1 * SHARKY_BG_WIDTH;
  sharky_u32 C00 = SharkyUnpackRgb565 (gSharkyBgPixels[Row0 + X0]);
  sharky_u32 C10 = SharkyUnpackRgb565 (gSharkyBgPixels[Row0 + X1]);
  sharky_u32 C01 = SharkyUnpackRgb565 (gSharkyBgPixels[Row1 + X0]);
  sharky_u32 C11 = SharkyUnpackRgb565 (gSharkyBgPixels[Row1 + X1]);

  sharky_u32 R = ((((C00 >> 16) & 0xFFu) * Ix + ((C10 >> 16) & 0xFFu) * Fx) * Iy +
                  (((C01 >> 16) & 0xFFu) * Ix + ((C11 >> 16) & 0xFFu) * Fx) * Fy + 32768u) >> 16;
  sharky_u32 G = ((((C00 >> 8)  & 0xFFu) * Ix + ((C10 >> 8)  & 0xFFu) * Fx) * Iy +
                  (((C01 >> 8)  & 0xFFu) * Ix + ((C11 >> 8)  & 0xFFu) * Fx) * Fy + 32768u) >> 16;
  sharky_u32 B = (((C00 & 0xFFu)         * Ix + (C10 & 0xFFu)         * Fx) * Iy +
                  ((C01 & 0xFFu)         * Ix + (C11 & 0xFFu)         * Fx) * Fy + 32768u) >> 16;
  return (R << 16) | (G << 8) | B;
}

/* Resolution-independent 8-tap isotropic frosted-glass backdrop blur (~18px on 3048x2032). */
static inline sharky_u32
SharkySampleBgGlass256 (sharky_i32 U256, sharky_i32 V256)
{
  const sharky_i32 Ra = (sharky_i32)((SHARKY_BG_WIDTH * 84u) / 100u);  /* ~10px axial on 3048px */
  const sharky_i32 Rd = (sharky_i32)((SHARKY_BG_WIDTH * 100u) / 100u); /* ~17px diagonal on 3048px */
  sharky_u32 S0 = SharkySampleBgBilinear256 (U256 - Ra, V256);
  sharky_u32 S1 = SharkySampleBgBilinear256 (U256 + Ra, V256);
  sharky_u32 S2 = SharkySampleBgBilinear256 (U256,      V256 - Ra);
  sharky_u32 S3 = SharkySampleBgBilinear256 (U256,      V256 + Ra);
  sharky_u32 S4 = SharkySampleBgBilinear256 (U256 - Rd, V256 - Rd);
  sharky_u32 S5 = SharkySampleBgBilinear256 (U256 + Rd, V256 - Rd);
  sharky_u32 S6 = SharkySampleBgBilinear256 (U256 - Rd, V256 + Rd);
  sharky_u32 S7 = SharkySampleBgBilinear256 (U256 + Rd, V256 + Rd);
  sharky_u32 R = (((S0 >> 16) & 0xFFu) + ((S1 >> 16) & 0xFFu) + ((S2 >> 16) & 0xFFu) + ((S3 >> 16) & 0xFFu) +
                  ((S4 >> 16) & 0xFFu) + ((S5 >> 16) & 0xFFu) + ((S6 >> 16) & 0xFFu) + ((S7 >> 16) & 0xFFu) + 4u) >> 3;
  sharky_u32 G = (((S0 >> 8)  & 0xFFu) + ((S1 >> 8)  & 0xFFu) + ((S2 >> 8)  & 0xFFu) + ((S3 >> 8)  & 0xFFu) +
                  ((S4 >> 8)  & 0xFFu) + ((S5 >> 8)  & 0xFFu) + ((S6 >> 8)  & 0xFFu) + ((S7 >> 8)  & 0xFFu) + 4u) >> 3;
  sharky_u32 B = ((S0 & 0xFFu)         + (S1 & 0xFFu)         + (S2 & 0xFFu)         + (S3 & 0xFFu) +
                  (S4 & 0xFFu)         + (S5 & 0xFFu)         + (S6 & 0xFFu)         + (S7 & 0xFFu)         + 4u) >> 3;
  return (R << 16) | (G << 8) | B;
}

static inline void
SharkyFillBgRect (const SHARKY_FB *Fb, sharky_i32 X, sharky_i32 Y, sharky_i32 W, sharky_i32 H)
{
  if (Fb == NULL || Fb->Pixels == NULL || W <= 0 || H <= 0 || Fb->Width == 0u || Fb->Height == 0u) {
    return;
  }
  sharky_i32 X0 = (X < 0) ? 0 : X;
  sharky_i32 Y0 = (Y < 0) ? 0 : Y;
  sharky_i32 X1 = X + W;
  sharky_i32 Y1 = Y + H;
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }
  if (X0 >= X1 || Y0 >= Y1) { return; }

  sharky_i64 MaxX = (sharky_i64)(SHARKY_BG_WIDTH  - 1u) * 256;
  sharky_i64 MaxY = (sharky_i64)(SHARKY_BG_HEIGHT - 1u) * 256;
  sharky_i64 OffX = 0, OffY = 0, SpanX = MaxX, SpanY = MaxY;
  if ((sharky_u64)Fb->Width * (sharky_u64)SHARKY_BG_HEIGHT >= (sharky_u64)Fb->Height * (sharky_u64)SHARKY_BG_WIDTH) {
    SpanY = (MaxX * (sharky_i64)Fb->Height) / (sharky_i64)Fb->Width;
    if (SpanY > MaxY) { SpanY = MaxY; }
    OffY = (MaxY - SpanY) / 2;
  } else {
    SpanX = (MaxY * (sharky_i64)Fb->Width) / (sharky_i64)Fb->Height;
    if (SpanX > MaxX) { SpanX = MaxX; }
    OffX = (MaxX - SpanX) / 2;
  }
  sharky_i64 DenX = (Fb->Width  > 1u) ? (sharky_i64)(Fb->Width  - 1u) : 1;
  sharky_i64 DenY = (Fb->Height > 1u) ? (sharky_i64)(Fb->Height - 1u) : 1;

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i64 V256 = OffY + ((sharky_i64)Py * SpanY) / DenY;
    if (V256 < 0)    { V256 = 0; }
    if (V256 > MaxY) { V256 = MaxY; }
    sharky_u32 Sy0 = (sharky_u32)V256 >> 8;
    sharky_u32 Sy1 = (Sy0 + 1u < SHARKY_BG_HEIGHT) ? (Sy0 + 1u) : (SHARKY_BG_HEIGHT - 1u);
    sharky_u32 Fy  = (sharky_u32)V256 & 0xFFu;
    sharky_u32 Iy  = 256u - Fy;
    const sharky_u16 *Src0 = gSharkyBgPixels + (sharky_usize)Sy0 * SHARKY_BG_WIDTH;
    const sharky_u16 *Src1 = gSharkyBgPixels + (sharky_usize)Sy1 * SHARKY_BG_WIDTH;

    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i64 U256 = OffX + ((sharky_i64)Px * SpanX) / DenX;
      if (U256 < 0)    { U256 = 0; }
      if (U256 > MaxX) { U256 = MaxX; }
      sharky_u32 Sx0 = (sharky_u32)U256 >> 8;
      sharky_u32 Sx1 = (Sx0 + 1u < SHARKY_BG_WIDTH) ? (Sx0 + 1u) : (SHARKY_BG_WIDTH - 1u);
      sharky_u32 Fx  = (sharky_u32)U256 & 0xFFu;
      sharky_u32 Ix  = 256u - Fx;

      sharky_u32 C00 = SharkyUnpackRgb565 (Src0[Sx0]);
      sharky_u32 C10 = SharkyUnpackRgb565 (Src0[Sx1]);
      sharky_u32 C01 = SharkyUnpackRgb565 (Src1[Sx0]);
      sharky_u32 C11 = SharkyUnpackRgb565 (Src1[Sx1]);

      sharky_u8 R = (sharky_u8)(((((C00 >> 16) & 0xFFu) * Ix + ((C10 >> 16) & 0xFFu) * Fx) * Iy +
                                 (((C01 >> 16) & 0xFFu) * Ix + ((C11 >> 16) & 0xFFu) * Fx) * Fy + 32768u) >> 16);
      sharky_u8 G = (sharky_u8)(((((C00 >> 8)  & 0xFFu) * Ix + ((C10 >> 8)  & 0xFFu) * Fx) * Iy +
                                 (((C01 >> 8)  & 0xFFu) * Ix + ((C11 >> 8)  & 0xFFu) * Fx) * Fy + 32768u) >> 16);
      sharky_u8 B = (sharky_u8)((((C00 & 0xFFu)         * Ix + (C10 & 0xFFu)         * Fx) * Iy +
                                 ((C01 & 0xFFu)         * Ix + (C11 & 0xFFu)         * Fx) * Fy + 32768u) >> 16);
      Row[Px] = SharkyPackRgb (Fb->Format, R, G, B);
    }
  }
}

static inline void
SharkyFillRectAlpha (
  const SHARKY_FB *Fb,
  sharky_i32       X,
  sharky_i32       Y,
  sharky_i32       W,
  sharky_i32       H,
  sharky_u32       RgbHex,
  sharky_u32       Alpha255
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || W <= 0 || H <= 0 || Alpha255 == 0u) { return; }
  sharky_i32 X0 = (X < 0) ? 0 : X;
  sharky_i32 Y0 = (Y < 0) ? 0 : Y;
  sharky_i32 X1 = X + W;
  sharky_i32 Y1 = Y + H;
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }
  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    for (sharky_i32 P = X0; P < X1; P++) {
      Row[P] = SharkyBlendRgb (Fb->Format, Row[P], RgbHex, Alpha255);
    }
  }
}

static inline void
SharkyDrawRoundedBox (
  const SHARKY_FB *Fb,
  sharky_i32       X,
  sharky_i32       Y,
  sharky_i32       W,
  sharky_i32       H,
  sharky_i32       Rad256,
  sharky_i32       Border256,
  sharky_u32       FillHex,
  sharky_u32       BorderHex,
  sharky_u32       HasBorder
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || W <= 0 || H <= 0) { return; }
  sharky_i64 Cx256 = ((sharky_i64)X * 2 + (sharky_i64)W) * 128;
  sharky_i64 Cy256 = ((sharky_i64)Y * 2 + (sharky_i64)H) * 128;
  sharky_i64 Hx256 = (sharky_i64)W * 128;
  sharky_i64 Hy256 = (sharky_i64)H * 128;
  sharky_i32 X0 = X - 2, Y0 = Y - 2, X1 = X + W + 2, Y1 = Y + H + 2;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  sharky_i32 RadCeil = (sharky_i32)((Rad256 + Border256 + 511) / 256);
  sharky_i32 Fx0 = X + RadCeil, Fx1 = X + W - RadCeil;
  sharky_i32 Fy0 = Y + RadCeil, Fy1 = Y + H - RadCeil;
  sharky_u32 FillPx = SharkyPackHex (Fb->Format, FillHex);

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_u32 FastY = (Py >= Fy0 && Py < Fy1) ? 1u : 0u;
    for (sharky_i32 Px = X0; Px < X1; Px++) {
      if (FastY && Px >= Fx0 && Px < Fx1) { Row[Px] = FillPx; continue; }
      sharky_i64 D = SharkyRoundedRectSdf256 (Px, Py, Cx256, Cy256, Hx256, Hy256, Rad256);
      sharky_i32 OuterCov = SharkyClampCov255 (D);
      if (OuterCov == 0) { continue; }
      if (!HasBorder || Border256 <= 0) {
        Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], FillHex, (sharky_u32)OuterCov);
      } else {
        sharky_u32 Col = SharkyBlendRgb (Fb->Format, Row[Px], BorderHex, (sharky_u32)OuterCov);
        sharky_i32 InnerCov = SharkyClampCov255 (D + Border256);
        if (InnerCov > 0) { Col = SharkyBlendRgb (Fb->Format, Col, FillHex, (sharky_u32)InnerCov); }
        Row[Px] = Col;
      }
    }
  }
}

static inline void
SharkyDrawGlassPillEx (
  const SHARKY_FB *Fb,
  sharky_i32       X,
  sharky_i32       Y,
  sharky_i32       W,
  sharky_i32       H,
  sharky_i32       Rad256,
  sharky_i32       Border256,
  sharky_u32       FillHex,
  sharky_u32       FillAlpha255,
  sharky_u32       BorderHex,
  sharky_u32       BorderAlpha255,
  sharky_u32       GradBorder
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || W <= 0 || H <= 0) { return; }
  sharky_i64 Cx256 = ((sharky_i64)X * 2 + (sharky_i64)W) * 128;
  sharky_i64 Cy256 = ((sharky_i64)Y * 2 + (sharky_i64)H) * 128;
  sharky_i64 Hx256 = (sharky_i64)W * 128;
  sharky_i64 Hy256 = (sharky_i64)H * 128;
  sharky_i32 X0 = X - 2, Y0 = Y - 2, X1 = X + W + 2, Y1 = Y + H + 2;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i64 D = SharkyRoundedRectSdf256 (Px, Py, Cx256, Cy256, Hx256, Hy256, Rad256);
      sharky_i32 OuterCov = SharkyClampCov255 (D);
      if (OuterCov == 0) { continue; }
      sharky_u32 Col = Row[Px];
      sharky_i32 InnerCov = (Border256 > 0) ? SharkyClampCov255 (D + Border256) : OuterCov;
      if (FillAlpha255 > 0u && InnerCov > 0) {
        sharky_u32 Fa = (FillAlpha255 * (sharky_u32)InnerCov + 127u) / 255u;
        Col = SharkyBlendRgb (Fb->Format, Col, FillHex, Fa);
      }
      if (Border256 > 0 && BorderAlpha255 > 0u) {
        sharky_i32 BdCov = OuterCov - InnerCov;
        if (BdCov > 0) {
          sharky_u32 BdCol = BorderHex;
          if (GradBorder) {
            sharky_i32 RelX = Px - X;
            sharky_u32 Ux = (RelX <= 0) ? 0u : ((RelX >= W) ? 255u : (sharky_u32)((RelX * 255) / W));
            BdCol = SharkyMixHex (SHARKY_COL_CYAN, 0xC498FFu, Ux);
          }
          sharky_u32 Ba = (BorderAlpha255 * (sharky_u32)BdCov + 127u) / 255u;
          Col = SharkyBlendRgb (Fb->Format, Col, BdCol, Ba);
        }
      }
      Row[Px] = Col;
    }
  }
}

/* Real-time backdrop-blurred Astral Frosted-Glass Card with Cyan->Violet->Orchid SDF border,
 * soft astral outer aura, and left luminous vertical starlight bar when selected. */
static inline void
SharkyDrawAstralCard (
  const SHARKY_FB *Fb,
  sharky_i32       X,
  sharky_i32       Y,
  sharky_i32       W,
  sharky_i32       H,
  sharky_i32       Rad256,
  sharky_i32       Border256,
  sharky_i32       GlowPadPx,
  sharky_u32       IsSelected,
  sharky_u32       ShowLeftPill,
  sharky_u32       TopTintHex,
  sharky_u32       BotTintHex,
  sharky_u32       TopAlpha255,
  sharky_u32       BotAlpha255
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || W <= 0 || H <= 0) { return; }
  sharky_i32 Pad = IsSelected ? GlowPadPx : 4;
  if (Pad < 4) { Pad = 4; }

  sharky_i64 Cx256 = ((sharky_i64)X * 2 + (sharky_i64)W) * 128;
  sharky_i64 Cy256 = ((sharky_i64)Y * 2 + (sharky_i64)H) * 128;
  sharky_i64 Hx256 = (sharky_i64)W * 128;
  sharky_i64 Hy256 = (sharky_i64)H * 128;
  sharky_i64 GlowW256 = (sharky_i64)GlowPadPx * 256;

  sharky_i32 X0 = X - Pad, Y0 = Y - Pad, X1 = X + W + Pad, Y1 = Y + H + Pad;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  /* Optional left vertical starlight pill geometry inside selected primary card */
  sharky_i32 PillInset = (W * 22) / 980;
  if (PillInset < 8) { PillInset = 8; }
  sharky_i32 PillW = (W * 7) / 980;
  if (PillW < 3) { PillW = 3; }
  sharky_i32 PillH = (H * 44) / 100;
  if (PillH < 16) { PillH = 16; }
  sharky_i64 PillCx256  = ((sharky_i64)(X + PillInset) * 2 + (sharky_i64)PillW) * 128;
  sharky_i64 PillCy256  = Cy256;
  sharky_i64 PillHx256  = (sharky_i64)PillW * 128;
  sharky_i64 PillHy256  = (sharky_i64)PillH * 128;
  sharky_i64 PillRad256 = PillHx256;

  sharky_i32 LeftWashW = (W * 30) / 100;
  if (LeftWashW < 32) { LeftWashW = 32; }
  sharky_i32 MidY  = Y + H / 2;
  sharky_i32 HalfH = (H > 2) ? (H / 2) : 1;

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i32 RelY = Py - Y;
    sharky_u32 Uy = (RelY <= 0) ? 0u : ((RelY >= H) ? 255u : (sharky_u32)((RelY * 255) / H));
    sharky_u32 TintHex = SharkyMixHex (TopTintHex, BotTintHex, Uy);
    sharky_u32 TintA   = (sharky_u32)((sharky_i32)TopAlpha255 + (((sharky_i32)BotAlpha255 - (sharky_i32)TopAlpha255) * (sharky_i32)Uy) / 255);

    sharky_i32 DyMid = Py - MidY;
    if (DyMid < 0) { DyMid = -DyMid; }
    sharky_u32 BellV = 0u;
    if (IsSelected && DyMid < (HalfH * 56) / 100) {
      sharky_i32 Span = (HalfH * 56) / 100;
      if (Span < 1) { Span = 1; }
      sharky_u32 Tv = (sharky_u32)(((Span - DyMid) * 255) / Span);
      BellV = (Tv * Tv) / 255u;
    }

    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i64 D = SharkyRoundedRectSdf256 (Px, Py, Cx256, Cy256, Hx256, Hy256, Rad256);
      if (D > GlowW256 + 256) { continue; }
      sharky_u32 Col = Row[Px];

      sharky_i32 RelX = Px - X;
      sharky_u32 Ux = (RelX <= 0) ? 0u : ((RelX >= W) ? 255u : (sharky_u32)((RelX * 255) / W));
      sharky_u32 GradPos = (Ux * 72u + Uy * 28u) / 100u;
      sharky_u32 GradHex = IsSelected ? SharkyAstralGradHex (GradPos) : 0x7A8AC6u;

      /* 1. Soft astral cyan->violet->orchid outer aura glow on selected card */
      if (IsSelected && D > 0 && GlowW256 > 0 && D < GlowW256) {
        sharky_i64 T = ((GlowW256 - D) * 255) / GlowW256;
        sharky_u32 Ga = (sharky_u32)((T * T * 72) / (255 * 255));
        if (Ga > 0u) {
          Col = SharkyBlendRgb (Fb->Format, Col, GradHex, Ga);
        }
      }

      sharky_i32 OuterCov = SharkyClampCov255 (D);
      if (OuterCov == 0) {
        Row[Px] = Col;
        continue;
      }

      /* 2. Frosted glass interior: 8-tap blurred starry sky + deep cosmic indigo tint */
      sharky_i32 U256, V256;
      SharkyMapBgCoord256 (Fb->Width, Fb->Height, Px, Py, &U256, &V256);
      sharky_u32 BlurHex  = SharkySampleBgGlass256 (U256, V256);
      sharky_u32 GlassHex = SharkyMixHex (BlurHex, TintHex, TintA);

      /* Subtle left cyan inner shimmer on selected card */
      if (IsSelected && BellV > 0u && RelX >= 0 && RelX < LeftWashW) {
        sharky_u32 Lf = (sharky_u32)(((LeftWashW - RelX) * 255) / LeftWashW);
        sharky_u32 WashA = (sharky_u32)(((sharky_u64)Lf * (sharky_u64)Lf * (sharky_u64)BellV * 40ULL) / (255ULL * 255ULL * 255ULL));
        if (WashA > 0u) {
          GlassHex = SharkyMixHex (GlassHex, SHARKY_COL_CYAN, WashA);
        }
      }

      /* Subtle 2px top inner specular highlight */
      if (RelY >= 1 && RelY <= 3 && D < -Border256) {
        GlassHex = SharkyMixHex (GlassHex, 0xFFFFFFu, IsSelected ? 48u : 24u);
      }

      sharky_i32 InnerCov = (Border256 > 0) ? SharkyClampCov255 (D + Border256) : OuterCov;
      if (InnerCov > 0) {
        Col = SharkyBlendRgb (Fb->Format, Col, GlassHex, (sharky_u32)InnerCov);

        /* Left luminous vertical starlight bar inside selected primary card */
        if (IsSelected && ShowLeftPill && RelX >= PillInset - 18 && RelX <= PillInset + PillW + 18) {
          sharky_i64 Dp = SharkyRoundedRectSdf256 (Px, Py, PillCx256, PillCy256, PillHx256, PillHy256, PillRad256);
          sharky_u32 PillHex = SharkyMixHex (0x94ECFFu, 0xC4A2FFu, Uy);
          if (Dp > 0 && Dp < 4608) {
            sharky_i64 Tg = ((4608 - Dp) * 255) / 4608;
            sharky_u32 Pga = (sharky_u32)(((sharky_u64)Tg * (sharky_u64)Tg * 68ULL * (sharky_u64)InnerCov) / (255ULL * 255ULL * 255ULL));
            if (Pga > 0u) { Col = SharkyBlendRgb (Fb->Format, Col, PillHex, Pga); }
          }
          sharky_i32 Pcov = SharkyClampCov255 (Dp);
          if (Pcov > 0) {
            sharky_u32 Eff = ((sharky_u32)Pcov * (sharky_u32)InnerCov + 127u) / 255u;
            Col = SharkyBlendRgb (Fb->Format, Col, PillHex, Eff);
          }
        }
      }

      /* 3. Crisp SDF border: Astral Cyan->Violet->Orchid gradient when selected, periwinkle rim when unselected */
      sharky_i32 BdCov = OuterCov - InnerCov;
      if (BdCov > 0 && Border256 > 0) {
        sharky_u32 BdA = IsSelected ? 245u : (112u + ((Uy < 85u) ? ((85u - Uy) * 34u) / 85u : 0u));
        sharky_u32 EffA = (BdA * (sharky_u32)BdCov + 127u) / 255u;
        Col = SharkyBlendRgb (Fb->Format, Col, GradHex, EffA);
      }

      Row[Px] = Col;
    }
  }
}

/* ---------- RLE UTF-8 Font Rendering ---------- */

static inline void
SharkyDecodeRleStream (
  const sharky_u8 *Data,
  sharky_u32       DataSize,
  sharky_u32       RowOffset,
  sharky_u32       Width,
  sharky_u8       *OutRow
  )
{
  for (sharky_u32 i = 0u; i < Width; i++) { OutRow[i] = 0u; }
  sharky_u32 Pos = RowOffset;
  sharky_u32 X = 0u;
  while (X < Width && Pos < DataSize) {
    sharky_u8 Ctrl = Data[Pos++];
    if ((Ctrl & 0x80u) != 0u) {
      sharky_u32 Cnt = (sharky_u32)(Ctrl & 0x7Fu) + 1u;
      if (Pos >= DataSize) { break; }
      sharky_u8 Val = Data[Pos++];
      if (X + Cnt > Width) { Cnt = Width - X; }
      for (sharky_u32 k = 0u; k < Cnt; k++) { OutRow[X++] = Val; }
    } else {
      sharky_u32 Cnt = (sharky_u32)Ctrl + 1u;
      if (Pos + Cnt > DataSize) { Cnt = DataSize - Pos; }
      if (X + Cnt > Width) { Cnt = Width - X; }
      for (sharky_u32 k = 0u; k < Cnt; k++) { OutRow[X++] = Data[Pos++]; }
    }
  }
}

static inline sharky_i32
SharkyLookupKern256 (const SHARKY_FONT_ATLAS *Atlas, sharky_u32 LeftCp, sharky_u32 RightCp)
{
  if (Atlas == NULL || Atlas->KernCount == 0u || LeftCp > 0x7Eu || RightCp > 0x7Eu) { return 0; }
  sharky_u16 Key = (sharky_u16)(((sharky_u16)LeftCp << 8) | (sharky_u16)RightCp);
  sharky_u32 Lo = 0u, Hi = Atlas->KernCount;
  while (Lo < Hi) {
    sharky_u32 Mid = Lo + ((Hi - Lo) >> 1);
    sharky_u16 Val = Atlas->Kerns[Mid].Pair;
    if (Val == Key) { return (sharky_i32)Atlas->Kerns[Mid].Kern256; }
    if (Val < Key)  { Lo = Mid + 1u; }
    else            { Hi = Mid; }
  }
  return 0;
}

static inline const SHARKY_FONT_GLYPH *
SharkyFindGlyph (const SHARKY_FONT_ATLAS *Atlas, sharky_u32 Cp)
{
  if (Atlas == NULL || Atlas->GlyphCount == 0u) { return NULL; }
  if (Cp >= SHARKY_FONT_ASCII_FIRST && Cp <= SHARKY_FONT_ASCII_LAST) {
    sharky_u32 Idx = Cp - SHARKY_FONT_ASCII_FIRST;
    if (Idx < Atlas->GlyphCount) { return &Atlas->Glyphs[Idx]; }
  }
  sharky_u32 Lo = SHARKY_FONT_ASCII_COUNT, Hi = Atlas->GlyphCount;
  while (Lo < Hi) {
    sharky_u32 Mid = Lo + ((Hi - Lo) >> 1);
    sharky_u32 Val = Atlas->Glyphs[Mid].Codepoint;
    if (Val == Cp) { return &Atlas->Glyphs[Mid]; }
    if (Val < Cp)  { Lo = Mid + 1u; }
    else           { Hi = Mid; }
  }
  return &Atlas->Glyphs[(sharky_u32)'?' - SHARKY_FONT_ASCII_FIRST];
}

static inline void
SharkyDrawAtlasGlyph (
  const SHARKY_FB         *Fb,
  const SHARKY_FONT_ATLAS *Atlas,
  const SHARKY_FONT_GLYPH *G,
  sharky_i32               DstX,
  sharky_i32               DstY,
  sharky_u32               ScaleNum,
  sharky_u32               ScaleDen,
  sharky_u32               FgHex
  )
{
  if (G == NULL || G->Width == 0u || G->Height == 0u || G->Width > SHARKY_FONT_MAX_GLYPH_W) { return; }
  const sharky_u8  *Data    = Atlas->RleData + G->DataOffset;
  const sharky_u32 *RowOffs = Atlas->RowOffsets + G->RowOffIdx;

  if (ScaleNum == ScaleDen) {
    sharky_u8 RowBuf[SHARKY_FONT_MAX_GLYPH_W];
    sharky_i32 Sw = (sharky_i32)G->Width, Sh = (sharky_i32)G->Height;
    sharky_i32 Y0 = (DstY < 0) ? -DstY : 0;
    sharky_i32 Y1 = Sh;
    if (DstY + Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height - DstY; }
    sharky_i32 X0 = (DstX < 0) ? -DstX : 0;
    sharky_i32 X1 = Sw;
    if (DstX + X1 > (sharky_i32)Fb->Width) { X1 = (sharky_i32)Fb->Width - DstX; }
    if (X0 >= X1 || Y0 >= Y1) { return; }
    for (sharky_i32 Sy = Y0; Sy < Y1; Sy++) {
      SharkyDecodeRleStream (Data, G->DataSize, RowOffs[Sy], G->Width, RowBuf);
      sharky_u32 *DstRow = Fb->Pixels + (sharky_usize)(DstY + Sy) * (sharky_usize)Fb->Stride + DstX;
      for (sharky_i32 Sx = X0; Sx < X1; Sx++) {
        sharky_u8 A = RowBuf[Sx];
        if (A != 0u) { DstRow[Sx] = SharkyBlendRgb (Fb->Format, DstRow[Sx], FgHex, (sharky_u32)A); }
      }
    }
    return;
  }

  sharky_i32 DstW = SharkyScaleI32 ((sharky_i32)G->Width,  ScaleNum, ScaleDen);
  sharky_i32 DstH = SharkyScaleI32 ((sharky_i32)G->Height, ScaleNum, ScaleDen);
  if (DstW <= 0 || DstH <= 0) { return; }
  sharky_u8 Row0[SHARKY_FONT_MAX_GLYPH_W], Row1[SHARKY_FONT_MAX_GLYPH_W];
  sharky_u32 Cached0 = 0xFFFFFFFFu, Cached1 = 0xFFFFFFFFu;

  sharky_i32 Dy0 = (DstY < 0) ? -DstY : 0;
  sharky_i32 Dy1 = DstH;
  if (DstY + Dy1 > (sharky_i32)Fb->Height) { Dy1 = (sharky_i32)Fb->Height - DstY; }
  sharky_i32 Dx0 = (DstX < 0) ? -DstX : 0;
  sharky_i32 Dx1 = DstW;
  if (DstX + Dx1 > (sharky_i32)Fb->Width) { Dx1 = (sharky_i32)Fb->Width - DstX; }
  if (Dx0 >= Dx1 || Dy0 >= Dy1) { return; }

  sharky_u32 SrcW = G->Width, SrcH = G->Height;
  for (sharky_i32 Dy = Dy0; Dy < Dy1; Dy++) {
    sharky_i64 Sy256 = ((((sharky_i64)Dy * 2 + 1) * (sharky_i64)SrcH * 128) / (sharky_i64)DstH) - 128;
    if (Sy256 < 0) { Sy256 = 0; }
    sharky_u32 Sy0 = (sharky_u32)Sy256 >> 8;
    if (Sy0 >= SrcH) { Sy0 = SrcH - 1u; }
    sharky_u32 Sy1 = (Sy0 + 1u < SrcH) ? (Sy0 + 1u) : (SrcH - 1u);
    sharky_u32 Fy = (sharky_u32)Sy256 & 0xFFu;

    if (Cached0 != Sy0) { SharkyDecodeRleStream (Data, G->DataSize, RowOffs[Sy0], SrcW, Row0); Cached0 = Sy0; }
    if (Cached1 != Sy1) {
      if (Sy1 == Sy0) { for (sharky_u32 i = 0u; i < SrcW; i++) { Row1[i] = Row0[i]; } }
      else            { SharkyDecodeRleStream (Data, G->DataSize, RowOffs[Sy1], SrcW, Row1); }
      Cached1 = Sy1;
    }

    sharky_u32 *DstRow = Fb->Pixels + (sharky_usize)(DstY + Dy) * (sharky_usize)Fb->Stride + DstX;
    for (sharky_i32 Dx = Dx0; Dx < Dx1; Dx++) {
      sharky_i64 Sx256 = ((((sharky_i64)Dx * 2 + 1) * (sharky_i64)SrcW * 128) / (sharky_i64)DstW) - 128;
      if (Sx256 < 0) { Sx256 = 0; }
      sharky_u32 Sx0 = (sharky_u32)Sx256 >> 8;
      if (Sx0 >= SrcW) { Sx0 = SrcW - 1u; }
      sharky_u32 Sx1 = (Sx0 + 1u < SrcW) ? (Sx0 + 1u) : (SrcW - 1u);
      sharky_u32 Fx = (sharky_u32)Sx256 & 0xFFu;

      sharky_u32 Top = (sharky_u32)Row0[Sx0] * (256u - Fx) + (sharky_u32)Row0[Sx1] * Fx;
      sharky_u32 Bot = (sharky_u32)Row1[Sx0] * (256u - Fx) + (sharky_u32)Row1[Sx1] * Fx;
      sharky_u32 A   = (Top * (256u - Fy) + Bot * Fy + 32768u) >> 16;
      if (A != 0u) {
        if (A > 255u) { A = 255u; }
        DstRow[Dx] = SharkyBlendRgb (Fb->Format, DstRow[Dx], FgHex, A);
      }
    }
  }
}

static inline sharky_i32
SharkyMeasureUtf8256 (const SHARKY_FONT_ATLAS *Atlas, const char *Text, sharky_u32 MaxBytes)
{
  if (Atlas == NULL || Text == NULL) { return 0; }
  sharky_i32 Total256 = 0;
  sharky_u32 Pos = 0u, Prev = 0u;
  while (Pos < MaxBytes && Text[Pos] != '\0') {
    sharky_u32 Cp = SharkyNextUtf8 (Text, &Pos);
    if (Cp == 0u) { break; }
    if (Prev != 0u) { Total256 += SharkyLookupKern256 (Atlas, Prev, Cp); }
    const SHARKY_FONT_GLYPH *G = SharkyFindGlyph (Atlas, Cp);
    if (G != NULL) { Total256 += (sharky_i32)G->Advance256; }
    Prev = Cp;
  }
  return Total256;
}

static inline sharky_i32
SharkyMeasureUtf8ScaledPx (const SHARKY_FONT_ATLAS *Atlas, const char *Text, sharky_u32 ScaleNum, sharky_u32 ScaleDen)
{
  sharky_i32 Raw256 = SharkyMeasureUtf8256 (Atlas, Text, SHARKY_MENU_TEXT_MAX);
  return (SharkyScaleI32 (Raw256, ScaleNum, ScaleDen) + 128) / 256;
}

static inline sharky_i32
SharkyDrawUtf8Text (
  const SHARKY_FB         *Fb,
  const SHARKY_FONT_ATLAS *Atlas,
  const char              *Text,
  sharky_i32               DstX,
  sharky_i32               CenterY,
  sharky_i32               MaxW,
  sharky_u32               AlignCenter,
  sharky_u32               ScaleNum,
  sharky_u32               ScaleDen,
  sharky_u32               FgHex
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || Atlas == NULL || Text == NULL || Text[0] == '\0' || MaxW <= 0) {
    return 0;
  }
  char RenderBuf[SHARKY_MENU_TEXT_MAX + 8u];
  SharkyCopyUtf8 (RenderBuf, SHARKY_MENU_TEXT_MAX, Text);
  sharky_u32 Len = 0u;
  while (RenderBuf[Len] != '\0') { Len++; }

  sharky_i32 MaxSrc256 = (ScaleNum > 0u)
                           ? (sharky_i32)(((sharky_i64)MaxW * (sharky_i64)ScaleDen * 256) / (sharky_i64)ScaleNum)
                           : (MaxW * 256);
  sharky_i32 Text256 = SharkyMeasureUtf8256 (Atlas, RenderBuf, Len);
  if (Text256 > MaxSrc256) {
    sharky_i32 Ell256 = SharkyMeasureUtf8256 (Atlas, "...", 3u);
    sharky_u32 BestByteEnd = 0u, Pos = 0u, Prev = 0u;
    sharky_i32 Acc256 = 0;
    while (Pos < Len) {
      sharky_u32 NextPos = Pos;
      sharky_u32 Cp = SharkyNextUtf8 (RenderBuf, &NextPos);
      if (Cp == 0u) { break; }
      sharky_i32 Step = (Prev != 0u ? SharkyLookupKern256 (Atlas, Prev, Cp) : 0);
      const SHARKY_FONT_GLYPH *G = SharkyFindGlyph (Atlas, Cp);
      if (G != NULL) { Step += (sharky_i32)G->Advance256; }
      if (Acc256 + Step + Ell256 > MaxSrc256) { break; }
      Acc256 += Step;
      BestByteEnd = NextPos;
      Prev = Cp;
      Pos = NextPos;
    }
    while (BestByteEnd > 0u && RenderBuf[BestByteEnd - 1u] == ' ') { BestByteEnd--; }
    RenderBuf[BestByteEnd + 0u] = '.';
    RenderBuf[BestByteEnd + 1u] = '.';
    RenderBuf[BestByteEnd + 2u] = '.';
    RenderBuf[BestByteEnd + 3u] = '\0';
    Len = BestByteEnd + 3u;
    Text256 = SharkyMeasureUtf8256 (Atlas, RenderBuf, Len);
  }

  sharky_i32 DrawnW = (SharkyScaleI32 (Text256, ScaleNum, ScaleDen) + 128) / 256;
  sharky_i32 StartX = AlignCenter ? (DstX + (MaxW - DrawnW) / 2) : DstX;

  sharky_i32 Pen256 = 0;
  sharky_u32 Pos = 0u, Prev = 0u;
  while (Pos < Len && RenderBuf[Pos] != '\0') {
    sharky_u32 Cp = SharkyNextUtf8 (RenderBuf, &Pos);
    if (Cp == 0u) { break; }
    if (Prev != 0u) { Pen256 += SharkyLookupKern256 (Atlas, Prev, Cp); }
    const SHARKY_FONT_GLYPH *G = SharkyFindGlyph (Atlas, Cp);
    if (G != NULL) {
      if (G->Width > 0u && G->Height > 0u) {
        sharky_i32 SrcX256 = Pen256 + (sharky_i32)G->BearingX * 256;
        sharky_i32 Gx = StartX + ((SharkyScaleI32 (SrcX256, ScaleNum, ScaleDen) + 128) / 256);
        sharky_i32 Gy = CenterY + SharkyScaleI32 ((sharky_i32)G->BearingY, ScaleNum, ScaleDen);
        SharkyDrawAtlasGlyph (Fb, Atlas, G, Gx, Gy, ScaleNum, ScaleDen, FgHex);
      }
      Pen256 += (sharky_i32)G->Advance256;
    }
    Prev = Cp;
  }
  return DrawnW;
}

/* ---------- Vector SDF Sparkles, Icons, Radio Checkmark, Countdown Ring & Keycaps ---------- */

static inline sharky_u32
SharkyDefaultAccentForIcon (SHARKY_ICON_KIND Icon)
{
  switch (Icon) {
    case SharkyIconWindows:  return SHARKY_COL_ACCENT_WIN;
    case SharkyIconMacOs:    return SHARKY_COL_ACCENT_MAC;
    case SharkyIconHyperOs:  return SHARKY_COL_ACCENT_HYP;
    case SharkyIconLinux:    return SHARKY_COL_ACCENT_LNX;
    case SharkyIconFastboot: return SHARKY_COL_ACCENT_FB;
    case SharkyIconDefault:  return SHARKY_COL_ACCENT_DEF;
    case SharkyIconPower:    return SHARKY_COL_ACCENT_PWR;
    default:                 return SHARKY_COL_ACCENT;
  }
}

/* 4-point star sparkle (✦) with luminous radial aura. */
static inline void
SharkyDrawSparkle4 (
  const SHARKY_FB *Fb,
  sharky_i32       Cx,
  sharky_i32       Cy,
  sharky_i32       Rad,
  sharky_u32       CoreHex,
  sharky_u32       GlowHex
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || Rad < 3) { return; }
  sharky_i32 Pad = Rad + 12;
  sharky_i32 X0 = Cx - Pad, Y0 = Cy - Pad, X1 = Cx + Pad, Y1 = Cy + Pad;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  sharky_u64 MaxS = SharkyISqrt64 ((sharky_u64)Rad << 12);
  sharky_u64 GlowR2 = (sharky_u64)((Rad * 3) / 2) * (sharky_u64)((Rad * 3) / 2);
  if (GlowR2 == 0u) { GlowR2 = 1u; }

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i32 Ay = (Py >= Cy) ? (Py - Cy) : (Cy - Py);
    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i32 Ax = (Px >= Cx) ? (Px - Cx) : (Cx - Px);
      sharky_u64 D2 = (sharky_u64)(Ax * Ax + Ay * Ay);
      if (D2 < GlowR2) {
        sharky_u64 Rem = GlowR2 - D2;
        sharky_u32 Ga = (sharky_u32)((Rem * Rem * 96ULL) / (GlowR2 * GlowR2));
        if (Ga > 0u) { Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], GlowHex, Ga); }
      }
      sharky_u64 Sum = SharkyISqrt64 ((sharky_u64)Ax << 12) + SharkyISqrt64 ((sharky_u64)Ay << 12);
      if (Sum < MaxS + 48u) {
        sharky_i64 Diff = (sharky_i64)Sum - (sharky_i64)MaxS;
        sharky_i32 Cov = (Diff <= 0) ? 255 : (sharky_i32)((48 - Diff) * 255 / 48);
        if (Cov > 0) { Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], CoreHex, (sharky_u32)Cov); }
      }
    }
  }
}

/* Horizontal astral gradient accent hairline fading left -> right. */
static inline void
SharkyDrawAstralHairline (const SHARKY_FB *Fb, sharky_i32 X0, sharky_i32 Y, sharky_i32 Len, sharky_i32 Thick)
{
  if (Fb == NULL || Fb->Pixels == NULL || Len <= 0 || Thick <= 0) { return; }
  for (sharky_i32 i = 0; i < Len; i++) {
    sharky_i32 Px = X0 + i;
    if (Px < 0 || Px >= (sharky_i32)Fb->Width) { continue; }
    sharky_u32 T = (sharky_u32)(((Len - i) * 255) / Len);
    sharky_u32 A = (T * T * 232u) / (255u * 255u);
    if (A == 0u) { continue; }
    sharky_u32 Pos = (sharky_u32)((i * 255) / Len);
    sharky_u32 Hex = SharkyMixHex (SHARKY_COL_CYAN, 0xBE94FFu, Pos);
    for (sharky_i32 t = 0; t < Thick; t++) {
      sharky_i32 Py = Y + t;
      if (Py < 0 || Py >= (sharky_i32)Fb->Height) { continue; }
      sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
      Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], Hex, A);
    }
  }
}

/* Far-right circular astral radio checkmark indicator. */
static inline void
SharkyDrawRadioIndicator (
  const SHARKY_FB *Fb,
  sharky_i32       Cx,
  sharky_i32       Cy,
  sharky_i32       Diam,
  sharky_u32       IsSelected
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || Diam < 14) { return; }
  sharky_i32 R = Diam / 2;
  sharky_i32 Pad = IsSelected ? (R / 2 + 4) : 3;
  sharky_i32 X0 = Cx - R - Pad, Y0 = Cy - R - Pad, X1 = Cx + R + Pad, Y1 = Cy + R + Pad;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  sharky_i64 Cx256 = (sharky_i64)Cx * 256 + 128;
  sharky_i64 Cy256 = (sharky_i64)Cy * 256 + 128;
  sharky_i64 R256  = (sharky_i64)Diam * 128;
  sharky_i64 Sw256 = (R256 * 14) / 100;
  if (Sw256 < 320) { Sw256 = 320; }
  sharky_i64 AuraR256 = (R256 * 145) / 100;

  sharky_i64 Ax = Cx256 - (R256 * 38) / 100, Ay = Cy256 + (R256 * 3)  / 100;
  sharky_i64 Bx = Cx256 - (R256 * 8)  / 100, By = Cy256 + (R256 * 33) / 100;
  sharky_i64 Ex = Cx256 + (R256 * 42) / 100, Ey = Cy256 - (R256 * 27) / 100;
  sharky_i64 ChkHalf = (R256 * 12) / 100;
  if (ChkHalf < 240) { ChkHalf = 240; }

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i64 Py256 = (sharky_i64)Py * 256 + 128;
    sharky_i64 Dy = Py256 - Cy256;
    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i64 Px256 = (sharky_i64)Px * 256 + 128;
      sharky_i64 Dx = Px256 - Cx256;
      sharky_i64 Len = (sharky_i64)SharkyISqrt64 ((sharky_u64)(Dx * Dx) + (sharky_u64)(Dy * Dy));
      if (IsSelected) {
        sharky_u32 Col = Row[Px];
        if (Len > R256 && Len < AuraR256 && AuraR256 > R256) {
          sharky_i64 Ta = ((AuraR256 - Len) * 255) / (AuraR256 - R256);
          sharky_u32 Ga = (sharky_u32)((Ta * Ta * 76) / (255 * 255));
          if (Ga > 0u) { Col = SharkyBlendRgb (Fb->Format, Col, 0x84DEFFu, Ga); }
        }
        sharky_i32 Cov = SharkyClampCov255 (Len - R256);
        if (Cov > 0) {
          sharky_i64 UxRaw = ((Dx + R256) * 255) / (2 * R256);
          sharky_u32 Ux = (UxRaw < 0) ? 0u : ((UxRaw > 255) ? 255u : (sharky_u32)UxRaw);
          sharky_u32 FillHex = SharkyMixHex (0x8AE8FFu, 0xBA9EFFu, Ux);
          Col = SharkyBlendRgb (Fb->Format, Col, FillHex, (sharky_u32)Cov);
          sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Ax, Ay, Bx, By) - ChkHalf;
          sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Bx, By, Ex, Ey) - ChkHalf;
          sharky_i32 ChkCov = SharkyClampCov255 ((D1 < D2) ? D1 : D2);
          if (ChkCov > 0) {
            sharky_u32 Eff = ((sharky_u32)ChkCov * (sharky_u32)Cov + 127u) / 255u;
            Col = SharkyBlendRgb (Fb->Format, Col, 0x0D1226u, Eff);
          }
        }
        Row[Px] = Col;
      } else {
        sharky_i64 RingD = Len - R256;
        if (RingD < 0) { RingD = -RingD; }
        sharky_i32 Cov = SharkyClampCov255 (RingD - Sw256 / 2);
        if (Cov > 0) {
          sharky_u32 A = ((sharky_u32)Cov * 154u + 127u) / 255u;
          Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], 0x94A2D6u, A);
        }
      }
    }
  }
}

/* Vector SDF OS & utility icons harmonized with Starlight Astral Glass palette. */
static inline void
SharkyDrawVectorIcon (
  const SHARKY_FB *Fb,
  SHARKY_ICON_KIND Icon,
  sharky_i32       Cx,
  sharky_i32       Cy,
  sharky_i32       Size,
  sharky_u32       AccentHex,
  sharky_u32       IsSelected
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || Size < 12) { return; }

  if (Icon == SharkyIconWindows) {
    sharky_i32 Gap  = Size / 12;
    if (Gap < 2) { Gap = 2; }
    sharky_i32 Pane = (Size - Gap) / 2;
    sharky_i32 Rad  = (Pane * 256 * 14) / 100;
    sharky_i32 X0   = Cx - (Pane + Gap / 2);
    sharky_i32 Y0   = Cy - (Pane + Gap / 2);
    sharky_i32 X1   = X0 + Pane + Gap;
    sharky_i32 Y1   = Y0 + Pane + Gap;
    sharky_u32 TL = IsSelected ? 0x84E0FFu : 0x6ABCE8u;
    sharky_u32 TR = IsSelected ? 0x68C2FFu : 0x58A4DEu;
    sharky_u32 BL = IsSelected ? 0x5CA8FFu : 0x4E92D4u;
    sharky_u32 BR = IsSelected ? 0x7E92FFu : 0x687ED2u;
    SharkyDrawRoundedBox (Fb, X0, Y0, Pane, Pane, Rad, 0, TL, 0, 0u);
    SharkyDrawRoundedBox (Fb, X1, Y0, Pane, Pane, Rad, 0, TR, 0, 0u);
    SharkyDrawRoundedBox (Fb, X0, Y1, Pane, Pane, Rad, 0, BL, 0, 0u);
    SharkyDrawRoundedBox (Fb, X1, Y1, Pane, Pane, Rad, 0, BR, 0, 0u);
    return;
  }

  if (Icon == SharkyIconHyperOs) {
    sharky_i32 SqW = Size;
    sharky_i32 SqX = Cx - SqW / 2, SqY = Cy - SqW / 2;
    sharky_i32 SqRad = (SqW * 256 * 29) / 100;
    SharkyDrawRoundedBox (Fb, SqX, SqY, SqW, SqW, SqRad, 0, IsSelected ? 0xFF7228u : 0xE66424u, 0, 0u);
    sharky_i32 St = (Size * 11) / 100;
    if (St < 2) { St = 2; }
    sharky_i32 InW = (Size * 58) / 100, InH = (Size * 46) / 100;
    sharky_i32 Ix0 = Cx - InW / 2, Iy0 = Cy - InH / 2;
    sharky_i32 BarR = St * 80, LeftSpan = (InW * 68) / 100;
    SharkyDrawRoundedBox (Fb, Ix0, Iy0, St, InH, BarR, 0, 0xFFFFFFu, 0, 0u);
    SharkyDrawRoundedBox (Fb, Ix0, Iy0, LeftSpan, St, BarR, 0, 0xFFFFFFu, 0, 0u);
    SharkyDrawRoundedBox (Fb, Ix0 + LeftSpan - St, Iy0, St, InH, BarR, 0, 0xFFFFFFu, 0, 0u);
    SharkyDrawRoundedBox (Fb, Ix0 + (LeftSpan - St) / 2, Iy0 + (InH * 36) / 100, St, InH - (InH * 36) / 100, BarR, 0, 0xFFFFFFu, 0, 0u);
    SharkyDrawRoundedBox (Fb, Ix0 + InW - St, Iy0, St, InH, BarR, 0, 0xFFFFFFu, 0, 0u);
    return;
  }

  sharky_u32 MainCol;
  if (Icon == SharkyIconLinux || Icon == SharkyIconGeneric) {
    MainCol = IsSelected ? AccentHex : SharkyMixHex (0x9CAADCu, AccentHex, 150u);
  } else {
    MainCol = IsSelected ? 0x9CE8FFu : 0xC4D2F6u;
  }

  sharky_i32 Half = Size / 2 + 4;
  sharky_i32 X0 = Cx - Half, Y0 = Cy - Half, X1 = Cx + Half, Y1 = Cy + Half;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  sharky_i64 Cx256 = (sharky_i64)Cx * 256 + 128;
  sharky_i64 Cy256 = (sharky_i64)Cy * 256 + 128;
  sharky_i64 R256  = (sharky_i64)Size * 128;
  sharky_i64 Sw256 = ((sharky_i64)Size * 256) / 12;
  if (Sw256 < 320) { Sw256 = 320; }

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i64 Py256 = (sharky_i64)Py * 256 + 128;
    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i64 Px256 = (sharky_i64)Px * 256 + 128;
      sharky_i64 Dist = 1000000;

      if (Icon == SharkyIconPower) {
        sharky_i64 Dx = Px256 - Cx256, Dy = Py256 - Cy256;
        sharky_i64 RadRing = (R256 * 76) / 100;
        sharky_i64 Len = (sharky_i64)SharkyISqrt64 ((sharky_u64)(Dx * Dx) + (sharky_u64)(Dy * Dy));
        sharky_i64 RingD = Len - RadRing;
        if (RingD < 0) { RingD = -RingD; }
        sharky_i64 AbsDx = (Dx < 0) ? -Dx : Dx;
        if (!(Dy < 0 && AbsDx * 100 < (-Dy) * 58)) {
          Dist = RingD - (Sw256 / 2);
        } else {
          sharky_i64 CapX = (RadRing * 50) / 100, CapY = -(RadRing * 86) / 100;
          Dist = (sharky_i64)SharkyISqrt64 ((sharky_u64)((AbsDx - CapX) * (AbsDx - CapX)) + (sharky_u64)((Dy - CapY) * (Dy - CapY))) - (Sw256 / 2);
        }
        sharky_i64 StemD = SharkySegmentSdf256 (Px256, Py256, Cx256, Cy256 - (R256 * 92) / 100, Cx256, Cy256 - (R256 * 8) / 100) - (Sw256 / 2);
        if (StemD < Dist) { Dist = StemD; }
      } else if (Icon == SharkyIconFastboot) {
        sharky_i64 Ax = Cx256 + (R256 * 14) / 100, Ay = Cy256 - (R256 * 86) / 100;
        sharky_i64 Bx = Cx256 - (R256 * 42) / 100, By = Cy256 + (R256 * 4)  / 100;
        sharky_i64 Ex = Cx256 + (R256 * 34) / 100, Ey = Cy256 - (R256 * 4)  / 100;
        sharky_i64 Fx = Cx256 - (R256 * 16) / 100, Fy = Cy256 + (R256 * 86) / 100;
        sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Ax, Ay, Bx, By) - (Sw256 * 52) / 100;
        sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Bx, By, Ex, Ey) - (Sw256 * 52) / 100;
        sharky_i64 D3 = SharkySegmentSdf256 (Px256, Py256, Ex, Ey, Fx, Fy) - (Sw256 * 52) / 100;
        Dist = D1;
        if (D2 < Dist) { Dist = D2; }
        if (D3 < Dist) { Dist = D3; }
      } else if (Icon == SharkyIconDefault) {
        sharky_i64 TopY = Cy256 - (R256 * 32) / 100, BotY = Cy256 + (R256 * 32) / 100;
        sharky_i64 Lx = Cx256 - (R256 * 66) / 100, Rx = Cx256 + (R256 * 66) / 100;
        sharky_i64 Head = (R256 * 26) / 100;
        sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Lx, TopY, Rx, TopY) - (Sw256 / 2);
        sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Rx - Head, TopY - Head, Rx, TopY) - (Sw256 / 2);
        sharky_i64 D3 = SharkySegmentSdf256 (Px256, Py256, Rx - Head, TopY + Head, Rx, TopY) - (Sw256 / 2);
        sharky_i64 D4 = SharkySegmentSdf256 (Px256, Py256, Rx, BotY, Lx, BotY) - (Sw256 / 2);
        sharky_i64 D5 = SharkySegmentSdf256 (Px256, Py256, Lx + Head, BotY - Head, Lx, BotY) - (Sw256 / 2);
        sharky_i64 D6 = SharkySegmentSdf256 (Px256, Py256, Lx + Head, BotY + Head, Lx, BotY) - (Sw256 / 2);
        Dist = D1;
        if (D2 < Dist) { Dist = D2; } if (D3 < Dist) { Dist = D3; }
        if (D4 < Dist) { Dist = D4; } if (D5 < Dist) { Dist = D5; } if (D6 < Dist) { Dist = D6; }
      } else {
        sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Cx256 - (R256 * 60) / 100, Cy256 - (R256 * 44) / 100,
                                             Cx256 - (R256 * 6) / 100, Cy256) - (Sw256 * 62) / 100;
        sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Cx256 - (R256 * 60) / 100, Cy256 + (R256 * 44) / 100,
                                             Cx256 - (R256 * 6) / 100, Cy256) - (Sw256 * 62) / 100;
        sharky_i64 D3 = SharkySegmentSdf256 (Px256, Py256, Cx256 + (R256 * 6) / 100, Cy256 + (R256 * 44) / 100,
                                             Cx256 + (R256 * 66) / 100, Cy256 + (R256 * 44) / 100) - (Sw256 * 62) / 100;
        Dist = D1;
        if (D2 < Dist) { Dist = D2; } if (D3 < Dist) { Dist = D3; }
      }

      sharky_i32 Cov = SharkyClampCov255 (Dist);
      if (Cov > 0) { Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], MainCol, (sharky_u32)Cov); }
    }
  }
}

/* Circular SDF countdown ring with luminous Starlight Cyan -> Lavender active sweep arc. */
static inline void
SharkyDrawCountdownRing (
  const SHARKY_FB *Fb,
  sharky_i32       Cx,
  sharky_i32       Cy,
  sharky_i32       Diam,
  sharky_u32       ProgressPermille,
  const char      *DigitText,
  sharky_u32       ScaleNum,
  sharky_u32       ScaleDen
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || Diam < 18) { return; }
  if (ProgressPermille > 1000u) { ProgressPermille = 1000u; }

  sharky_i32 Rad = Diam / 2;
  sharky_i32 Pad = (Diam >= 36) ? 6 : 3;
  sharky_i32 X0 = Cx - Rad - Pad, Y0 = Cy - Rad - Pad;
  sharky_i32 X1 = Cx + Rad + Pad, Y1 = Cy + Rad + Pad;
  if (X0 < 0) { X0 = 0; }
  if (Y0 < 0) { Y0 = 0; }
  if (X1 > (sharky_i32)Fb->Width)  { X1 = (sharky_i32)Fb->Width; }
  if (Y1 > (sharky_i32)Fb->Height) { Y1 = (sharky_i32)Fb->Height; }

  sharky_i64 Cx256 = (sharky_i64)Cx * 256 + 128;
  sharky_i64 Cy256 = (sharky_i64)Cy * 256 + 128;
  sharky_i64 R256  = (sharky_i64)Diam * 128 - 384;
  sharky_i64 Thick256 = SharkyScaleI32 (5 * 256, ScaleNum, ScaleDen);
  if (Thick256 < 512) { Thick256 = 512; }
  sharky_i64 HalfT = Thick256 / 2;

  sharky_i64 Cap0X = Cx256;
  sharky_i64 Cap0Y = Cy256 - R256;
  sharky_i64 Cap1X = Cx256 + ((R256 * SharkySin1000Q10 (ProgressPermille)) / 1024);
  sharky_i64 Cap1Y = Cy256 - ((R256 * SharkyCos1000Q10 (ProgressPermille)) / 1024);

  for (sharky_i32 Py = Y0; Py < Y1; Py++) {
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i64 Py256 = (sharky_i64)Py * 256 + 128;
    sharky_i64 Dy = Py256 - Cy256;
    for (sharky_i32 Px = X0; Px < X1; Px++) {
      sharky_i64 Px256 = (sharky_i64)Px * 256 + 128;
      sharky_i64 Dx = Px256 - Cx256;
      sharky_i64 Len = (sharky_i64)SharkyISqrt64 ((sharky_u64)(Dx * Dx) + (sharky_u64)(Dy * Dy));
      sharky_u32 Col = Row[Px];

      sharky_i32 DiscCov = SharkyClampCov255 (Len - (R256 + HalfT));
      if (DiscCov > 0) {
        Col = SharkyBlendRgb (Fb->Format, Col, 0x0C1022u, ((sharky_u32)DiscCov * 160u) / 255u);
      }

      sharky_i64 RingD = Len - R256;
      if (RingD < 0) { RingD = -RingD; }
      sharky_i32 TrackCov = SharkyClampCov255 (RingD - HalfT);
      if (TrackCov > 0) {
        Col = SharkyBlendRgb (Fb->Format, Col, 0x4C588Au, ((sharky_u32)TrackCov * 145u) / 255u);
      }

      if (ProgressPermille > 0u) {
        sharky_u32 Ang = SharkyAngleCw1000 (Dx, Dy);
        sharky_i64 ArcD = 1000000;
        if (ProgressPermille >= 998u || Ang <= ProgressPermille) {
          ArcD = RingD - HalfT;
        }
        sharky_i64 D0x = Px256 - Cap0X, D0y = Py256 - Cap0Y;
        sharky_i64 D1x = Px256 - Cap1X, D1y = Py256 - Cap1Y;
        sharky_i64 C0 = (sharky_i64)SharkyISqrt64 ((sharky_u64)(D0x * D0x + D0y * D0y)) - HalfT;
        sharky_i64 C1 = (sharky_i64)SharkyISqrt64 ((sharky_u64)(D1x * D1x + D1y * D1y)) - HalfT;
        if (C0 < ArcD) { ArcD = C0; }
        if (C1 < ArcD) { ArcD = C1; }

        sharky_u32 Tcol = (Ang * 255u) / ((ProgressPermille > 10u) ? ProgressPermille : 10u);
        if (Tcol > 255u) { Tcol = 255u; }
        sharky_u32 ArcHex = SharkyMixHex (SHARKY_COL_CYAN, 0xC298FFu, Tcol);

        if (ArcD > 0 && ArcD < 768) {
          sharky_u32 Ga = (sharky_u32)(((768 - ArcD) * 72) / 768);
          Col = SharkyBlendRgb (Fb->Format, Col, ArcHex, Ga);
        }
        sharky_i32 ArcCov = SharkyClampCov255 (ArcD);
        if (ArcCov > 0) {
          Col = SharkyBlendRgb (Fb->Format, Col, ArcHex, (sharky_u32)ArcCov);
        }
      }
      Row[Px] = Col;
    }
  }

  if (DigitText != NULL && DigitText[0] != '\0') {
    SharkyDrawUtf8Text (Fb, &gSharkyFontSm, DigitText, Cx - Rad, Cy, Diam, 1u,
                        (ScaleNum * 96u) / 100u, ScaleDen, 0xF6FAFFu);
  }
}

/* ---------- Bottom-Left Keycap Legend ---------- */

typedef enum {
  SharkyKeyUp    = 1,
  SharkyKeyDown  = 2,
  SharkyKeyEnter = 3
} SHARKY_KEYCAP_KIND;

static inline void
SharkyDrawKeycap (
  const SHARKY_FB   *Fb,
  sharky_i32         X,
  sharky_i32         Y,
  sharky_i32         Sz,
  SHARKY_KEYCAP_KIND Kind,
  sharky_u32         ScaleNum,
  sharky_u32         ScaleDen
  )
{
  sharky_i32 Rad256 = SharkyScaleI32 (11 * 256, ScaleNum, ScaleDen);
  sharky_i32 Bd256  = SharkyScaleI32 (448, ScaleNum, ScaleDen);
  if (Bd256 < 256) { Bd256 = 256; }
  SharkyDrawGlassPillEx (Fb, X, Y, Sz, Sz, Rad256, Bd256, 0x161C3Au, 158u, 0x8494CEu, 140u, 0u);

  sharky_i32 Cx = X + Sz / 2, Cy = Y + Sz / 2;
  sharky_i32 Half = (Sz * 38) / 100;
  sharky_i64 Cx256 = (sharky_i64)Cx * 256 + 128;
  sharky_i64 Cy256 = (sharky_i64)Cy * 256 + 128;
  sharky_i64 R256  = (sharky_i64)Half * 256;
  sharky_i64 Sw256 = (R256 * 18) / 100;
  if (Sw256 < 240) { Sw256 = 240; }

  for (sharky_i32 Py = Cy - Half - 2; Py <= Cy + Half + 2; Py++) {
    if (Py < 0 || Py >= (sharky_i32)Fb->Height) { continue; }
    sharky_u32 *Row = Fb->Pixels + (sharky_usize)Py * (sharky_usize)Fb->Stride;
    sharky_i64 Py256 = (sharky_i64)Py * 256 + 128;
    for (sharky_i32 Px = Cx - Half - 2; Px <= Cx + Half + 2; Px++) {
      if (Px < 0 || Px >= (sharky_i32)Fb->Width) { continue; }
      sharky_i64 Px256 = (sharky_i64)Px * 256 + 128;
      sharky_i64 D = 1000000;
      if (Kind == SharkyKeyUp) {
        sharky_i64 TopY = Cy256 - (R256 * 72) / 100, BotY = Cy256 + (R256 * 72) / 100, Hd = (R256 * 48) / 100;
        sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Cx256, TopY, Cx256, BotY) - Sw256 / 2;
        sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Cx256, TopY, Cx256 - Hd, TopY + Hd) - Sw256 / 2;
        sharky_i64 D3 = SharkySegmentSdf256 (Px256, Py256, Cx256, TopY, Cx256 + Hd, TopY + Hd) - Sw256 / 2;
        D = (D1 < D2) ? D1 : D2; if (D3 < D) { D = D3; }
      } else if (Kind == SharkyKeyDown) {
        sharky_i64 TopY = Cy256 - (R256 * 72) / 100, BotY = Cy256 + (R256 * 72) / 100, Hd = (R256 * 48) / 100;
        sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Cx256, TopY, Cx256, BotY) - Sw256 / 2;
        sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Cx256, BotY, Cx256 - Hd, BotY - Hd) - Sw256 / 2;
        sharky_i64 D3 = SharkySegmentSdf256 (Px256, Py256, Cx256, BotY, Cx256 + Hd, BotY - Hd) - Sw256 / 2;
        D = (D1 < D2) ? D1 : D2; if (D3 < D) { D = D3; }
      } else {
        sharky_i64 Rx = Cx256 + (R256 * 64) / 100, Lx = Cx256 - (R256 * 60) / 100;
        sharky_i64 TopY = Cy256 - (R256 * 44) / 100, BotY = Cy256 + (R256 * 26) / 100, Hd = (R256 * 36) / 100;
        sharky_i64 D1 = SharkySegmentSdf256 (Px256, Py256, Rx, TopY, Rx, BotY) - Sw256 / 2;
        sharky_i64 D2 = SharkySegmentSdf256 (Px256, Py256, Rx, BotY, Lx, BotY) - Sw256 / 2;
        sharky_i64 D3 = SharkySegmentSdf256 (Px256, Py256, Lx, BotY, Lx + Hd, BotY - Hd) - Sw256 / 2;
        sharky_i64 D4 = SharkySegmentSdf256 (Px256, Py256, Lx, BotY, Lx + Hd, BotY + Hd) - Sw256 / 2;
        D = (D1 < D2) ? D1 : D2; if (D3 < D) { D = D3; } if (D4 < D) { D = D4; }
      }
      sharky_i32 Cov = SharkyClampCov255 (D);
      if (Cov > 0) { Row[Px] = SharkyBlendRgb (Fb->Format, Row[Px], 0xDAE4FCu, (sharky_u32)Cov); }
    }
  }
}

static inline void
SharkyDrawKeycapLegend (const SHARKY_FB *Fb, const SHARKY_MENU_LAYOUT *L)
{
  if (Fb == NULL || Fb->Pixels == NULL || L == NULL) { return; }
  const char *LblNav  = L->LangEn ? "Vol/Arrows Navigate" : "音量+/- 切换";
  const char *LblBoot = L->LangEn ? "Power/Enter Boot"    : "电源/回车 确认启动";

  sharky_u32 TxtNum = (L->ScaleNum * 86u) / 100u;
  sharky_i32 KeySz  = SharkyScaleI32 (46, L->ScaleNum, L->ScaleDen);
  if (KeySz < 18) { KeySz = 18; }
  sharky_i32 KeyGap = SharkyScaleI32 (10, L->ScaleNum, L->ScaleDen);
  sharky_i32 LblGap = SharkyScaleI32 (18, L->ScaleNum, L->ScaleDen);
  sharky_i32 GrpGap = SharkyScaleI32 (52, L->ScaleNum, L->ScaleDen);

  sharky_i32 CurX = L->ColX;
  sharky_i32 KeyY = L->FooterCenterY - KeySz / 2;
  sharky_i32 Cy   = L->FooterCenterY;
  sharky_i32 RightLim = L->ColX + L->ColW + SharkyScaleI32 (120, L->ScaleNum, L->ScaleDen);
  if (RightLim > (sharky_i32)Fb->Width - 20) { RightLim = (sharky_i32)Fb->Width - 20; }

  SharkyDrawKeycap (Fb, CurX, KeyY, KeySz, SharkyKeyUp, L->ScaleNum, L->ScaleDen);
  CurX += KeySz + KeyGap;
  SharkyDrawKeycap (Fb, CurX, KeyY, KeySz, SharkyKeyDown, L->ScaleNum, L->ScaleDen);
  CurX += KeySz + LblGap;
  if (CurX < RightLim) {
    CurX += SharkyDrawUtf8Text (Fb, &gSharkyFontSm, LblNav, CurX, Cy, RightLim - CurX, 0u,
                                TxtNum, L->ScaleDen, SHARKY_COL_HINT_TX);
  }
  CurX += GrpGap;
  if (CurX + KeySz + LblGap + 40 < RightLim) {
    SharkyDrawKeycap (Fb, CurX, KeyY, KeySz, SharkyKeyEnter, L->ScaleNum, L->ScaleDen);
    CurX += KeySz + LblGap;
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, LblBoot, CurX, Cy, RightLim - CurX, 0u,
                              TxtNum, L->ScaleDen, SHARKY_COL_HINT_TX);
  }
}

/* ---------- Layout Computation ---------- */

static inline void
SharkyInitMenuSpec (SHARKY_MENU_SPEC *Spec, sharky_u32 LangEn)
{
  if (Spec == NULL) { return; }
  Spec->LangEn = LangEn ? 1u : 0u;
  Spec->ItemCount = 0u;
  Spec->ClockText[0] = '\0';
  if (Spec->LangEn) {
    SharkyCopyUtf8 (Spec->Eyebrow, sizeof (Spec->Eyebrow), "Xiaomi Pad 6S Pro");
    SharkyCopyUtf8 (Spec->Title, sizeof (Spec->Title), "Select Boot OS");
    SharkyCopyUtf8 (Spec->HwInfo, sizeof (Spec->HwInfo), "8 GB RAM  ·  128 GB Storage  ·  SM8550");
    SharkyCopyUtf8 (Spec->FooterHint, sizeof (Spec->FooterHint), "Vol/Arrows Navigate · Power/Enter Boot");
  } else {
    SharkyCopyUtf8 (Spec->Eyebrow, sizeof (Spec->Eyebrow), "小米平板 6S Pro");
    SharkyCopyUtf8 (Spec->Title, sizeof (Spec->Title), "选择启动系统");
    SharkyCopyUtf8 (Spec->HwInfo, sizeof (Spec->HwInfo), "8 GB 内存  ·  128 GB 存储  ·  SM8550");
    SharkyCopyUtf8 (Spec->FooterHint, sizeof (Spec->FooterHint), "音量+/- 切换 · 电源/回车 确认启动");
  }
  for (sharky_u32 i = 0u; i < SHARKY_MENU_MAX_ITEMS; i++) {
    Spec->Items[i].Label[0] = '\0';
    Spec->Items[i].Subtitle[0] = '\0';
    Spec->Items[i].Icon = SharkyIconGeneric;
    Spec->Items[i].Role = SharkyRolePrimary;
    Spec->Items[i].AccentHex = 0u;
    Spec->Items[i].Shortcut = 0u;
  }
}

static inline void
SharkyRectUnion (SHARKY_RECT *Acc, const SHARKY_RECT *Add)
{
  if (Add->W <= 0 || Add->H <= 0) { return; }
  if (Acc->W <= 0 || Acc->H <= 0) { *Acc = *Add; return; }
  sharky_i32 X0 = (Acc->X < Add->X) ? Acc->X : Add->X;
  sharky_i32 Y0 = (Acc->Y < Add->Y) ? Acc->Y : Add->Y;
  sharky_i32 X1 = ((Acc->X + Acc->W) > (Add->X + Add->W)) ? (Acc->X + Acc->W) : (Add->X + Add->W);
  sharky_i32 Y1 = ((Acc->Y + Acc->H) > (Add->Y + Add->H)) ? (Acc->Y + Acc->H) : (Add->Y + Add->H);
  Acc->X = X0; Acc->Y = Y0; Acc->W = X1 - X0; Acc->H = Y1 - Y0;
}

static inline void
SharkyComputeLayoutRich (
  sharky_u32              Width,
  sharky_u32              Height,
  const SHARKY_MENU_SPEC *Spec,
  SHARKY_MENU_LAYOUT     *Out
  )
{
  sharky_u32 ItemCount = (Spec != NULL) ? Spec->ItemCount : 0u;
  if (ItemCount == 0u) { ItemCount = 1u; }
  if (ItemCount > SHARKY_MENU_MAX_ITEMS) { ItemCount = SHARKY_MENU_MAX_ITEMS; }

  Out->ItemCount = ItemCount;
  Out->LangEn    = (Spec != NULL) ? Spec->LangEn : 0u;
  if (Spec != NULL) {
    Out->Spec = *Spec;
    Out->Spec.ItemCount = ItemCount;
  } else {
    SharkyInitMenuSpec (&Out->Spec, 0u);
    Out->Spec.ItemCount = ItemCount;
  }

  sharky_u32 PrimaryCount = 0u, UtilityCount = 0u;
  for (sharky_u32 i = 0u; i < SHARKY_MENU_MAX_ITEMS; i++) {
    Out->CardRect[i].X = 0; Out->CardRect[i].Y = 0;
    Out->CardRect[i].W = 0; Out->CardRect[i].H = 0;
    if (i < ItemCount) {
      if (Out->Spec.Items[i].Role == SharkyRoleUtility) { UtilityCount++; }
      else                                              { PrimaryCount++; }
    }
  }
  Out->PrimaryCount = PrimaryCount;
  Out->UtilityCount = UtilityCount;

  sharky_u32 MinDim   = (Width < Height) ? Width : Height;
  sharky_u32 ScaleNum = MinDim;
  sharky_u32 ScaleDen = SHARKY_MENU_REF_HEIGHT;

  sharky_u32 RefColW   = 980u;
  sharky_u32 RefCardH  = (PrimaryCount <= 1u) ? 252u :
                         ((PrimaryCount == 2u) ? 210u :
                         ((PrimaryCount == 3u) ? 168u :
                         ((PrimaryCount == 4u) ? 140u : 114u)));
  sharky_u32 RefCardGap = (PrimaryCount <= 2u) ? 36u : ((PrimaryCount <= 4u) ? 24u : 18u);
  sharky_u32 RefPrimH   = (PrimaryCount > 0u) ? (PrimaryCount * RefCardH + (PrimaryCount - 1u) * RefCardGap) : 0u;
  sharky_u32 RefUtilGap = (UtilityCount > 0u) ? 44u : 0u;
  sharky_u32 RefUtilH   = (UtilityCount > 0u) ? 114u : 0u;
  sharky_u32 RefStGap   = 52u;
  sharky_u32 RefStH     = 98u;
  sharky_u32 RefHeaderH = 316u; /* Eyebrow + Title + AccentLine + HwInfo + StageGap */
  sharky_u32 RefTotalH  = RefHeaderH + RefPrimH + RefUtilGap + RefUtilH + RefStGap + RefStH + 220u;

  if (Width > 0u) {
    sharky_u64 MaxScaleH = ((sharky_u64)Width * 84u * ScaleDen) / (100u * (sharky_u64)RefColW);
    if (MaxScaleH < (sharky_u64)ScaleNum) { ScaleNum = (sharky_u32)MaxScaleH; }
  }
  if (Height > 0u && RefTotalH > 0u) {
    sharky_u64 MaxScaleV = ((sharky_u64)Height * 92u * ScaleDen) / (100u * (sharky_u64)RefTotalH);
    if (MaxScaleV < (sharky_u64)ScaleNum) { ScaleNum = (sharky_u32)MaxScaleV; }
  }
  if (ScaleNum < 256u) { ScaleNum = 256u; }

  Out->ScaleNum = ScaleNum;
  Out->ScaleDen = ScaleDen;

  sharky_i32 ColW = SharkyScaleI32 ((sharky_i32)RefColW, ScaleNum, ScaleDen);
  sharky_i32 MarginX = SharkyScaleI32 (124, ScaleNum, ScaleDen);
  if (ColW > (sharky_i32)Width - 40) { ColW = (sharky_i32)Width - 40; }
  if (ColW < 120) { ColW = (sharky_i32)Width; }

  /* Landscape: anchor left inside starry-sky negative space; Portrait: center horizontally */
  sharky_i32 ColX = (Width >= Height) ? MarginX : (((sharky_i32)Width - ColW) / 2);
  if (ColX + ColW > (sharky_i32)Width - 16) { ColX = ((sharky_i32)Width - ColW) / 2; }
  if (ColX < 8) { ColX = 8; }
  Out->ColX = ColX;
  Out->ColW = ColW;

  sharky_i32 CardH   = SharkyScaleI32 ((sharky_i32)RefCardH,   ScaleNum, ScaleDen);
  sharky_i32 CardGap = SharkyScaleI32 ((sharky_i32)RefCardGap, ScaleNum, ScaleDen);
  if (CardH < 32)   { CardH = 32; }
  if (CardGap < 6)  { CardGap = 6; }
  sharky_i32 PrimH   = (PrimaryCount > 0u) ? ((sharky_i32)PrimaryCount * CardH + (sharky_i32)(PrimaryCount - 1u) * CardGap) : 0;
  sharky_i32 UtilGap = (UtilityCount > 0u) ? SharkyScaleI32 (44,  ScaleNum, ScaleDen) : 0;
  sharky_i32 UtilH   = (UtilityCount > 0u) ? SharkyScaleI32 (114, ScaleNum, ScaleDen) : 0;
  sharky_i32 StGap   = SharkyScaleI32 (52, ScaleNum, ScaleDen);
  sharky_i32 StH     = SharkyScaleI32 (98, ScaleNum, ScaleDen);
  if (StH < 30) { StH = 30; }

  Out->FooterCenterY = (sharky_i32)Height - SharkyScaleI32 (178, ScaleNum, ScaleDen);

  sharky_i32 HeaderToCard = SharkyScaleI32 (316, ScaleNum, ScaleDen);
  sharky_i32 StackH = HeaderToCard + PrimH + UtilGap + UtilH + StGap + StH;
  sharky_i32 AvailBot = Out->FooterCenterY - SharkyScaleI32 (90, ScaleNum, ScaleDen);
  sharky_i32 TopAnchor = (AvailBot - StackH) / 2 + SharkyScaleI32 (22, ScaleNum, ScaleDen);
  if (PrimaryCount == 1u && UtilityCount == 2u && Width == 3048u && Height == 2032u) {
    TopAnchor = 436; /* Exact art-directed anchor aligned eye-to-eye with her glowing star */
  }
  if (TopAnchor < SharkyScaleI32 (72, ScaleNum, ScaleDen)) {
    TopAnchor = SharkyScaleI32 (72, ScaleNum, ScaleDen);
  }

  Out->EyebrowCenterY = TopAnchor;

  Out->TitleRect.X = ColX;
  Out->TitleRect.Y = TopAnchor + SharkyScaleI32 (46, ScaleNum, ScaleDen);
  Out->TitleRect.W = ColW;
  Out->TitleRect.H = SharkyScaleI32 (92, ScaleNum, ScaleDen);

  Out->AccentLineY = TopAnchor + SharkyScaleI32 (158, ScaleNum, ScaleDen);

  Out->HwPillRect.X = ColX;
  Out->HwPillRect.Y = TopAnchor + SharkyScaleI32 (188, ScaleNum, ScaleDen);
  Out->HwPillRect.W = ColW;
  Out->HwPillRect.H = SharkyScaleI32 (44, ScaleNum, ScaleDen);

  sharky_i32 StageY = TopAnchor + HeaderToCard;
  sharky_u32 PIdx = 0u;
  for (sharky_u32 i = 0u; i < ItemCount; i++) {
    if (Out->Spec.Items[i].Role != SharkyRolePrimary) { continue; }
    Out->CardRect[i].X = ColX;
    Out->CardRect[i].Y = StageY + (sharky_i32)PIdx * (CardH + CardGap);
    Out->CardRect[i].W = ColW;
    Out->CardRect[i].H = CardH;
    PIdx++;
  }

  sharky_i32 AfterPrimY = StageY + PrimH;
  Out->UtilCapsuleRect.X = 0; Out->UtilCapsuleRect.Y = 0;
  Out->UtilCapsuleRect.W = 0; Out->UtilCapsuleRect.H = 0;
  if (UtilityCount > 0u) {
    sharky_i32 UtilY = AfterPrimY + UtilGap;
    Out->UtilCapsuleRect.X = ColX;
    Out->UtilCapsuleRect.Y = UtilY;
    Out->UtilCapsuleRect.W = ColW;
    Out->UtilCapsuleRect.H = UtilH;

    sharky_i32 SegW = ColW / (sharky_i32)UtilityCount;
    sharky_u32 UIdx = 0u;
    for (sharky_u32 i = 0u; i < ItemCount; i++) {
      if (Out->Spec.Items[i].Role != SharkyRoleUtility) { continue; }
      Out->CardRect[i].X = ColX + (sharky_i32)UIdx * SegW;
      Out->CardRect[i].Y = UtilY;
      Out->CardRect[i].W = (UIdx + 1u == UtilityCount) ? (ColX + ColW - Out->CardRect[i].X) : SegW;
      Out->CardRect[i].H = UtilH;
      UIdx++;
    }
    AfterPrimY = UtilY + UtilH;
  }

  Out->GlowPadPx = SharkyScaleI32 (32, ScaleNum, ScaleDen);
  if (Out->GlowPadPx < 8) { Out->GlowPadPx = 8; }
  /* Guarantee GlowPadPx never spills across StGap into StatusBounds */
  if (UtilityCount == 0u && Out->GlowPadPx > StGap - 8) {
    Out->GlowPadPx = (StGap > 12) ? (StGap - 8) : 4;
  }

  Out->StatusBounds.X = ColX;
  Out->StatusBounds.Y = AfterPrimY + StGap;
  Out->StatusBounds.W = ColW;
  Out->StatusBounds.H = StH;

  Out->CardsBounds.X = 0; Out->CardsBounds.Y = 0;
  Out->CardsBounds.W = 0; Out->CardsBounds.H = 0;
  for (sharky_u32 i = 0u; i < ItemCount; i++) {
    sharky_i32 Pad = (Out->Spec.Items[i].Role == SharkyRolePrimary) ? (Out->GlowPadPx + 4) : 6;
    SHARKY_RECT Padded = {
      Out->CardRect[i].X - Pad, Out->CardRect[i].Y - Pad,
      Out->CardRect[i].W + 2 * Pad, Out->CardRect[i].H + 2 * Pad
    };
    SharkyRectUnion (&Out->CardsBounds, &Padded);
  }
  /* Clip CardsBounds bottom strictly above StatusBounds.Y */
  if (Out->CardsBounds.Y + Out->CardsBounds.H > Out->StatusBounds.Y) {
    Out->CardsBounds.H = Out->StatusBounds.Y - Out->CardsBounds.Y;
  }

  Out->CardRadius256     = SharkyScaleI32 (32 * 256, ScaleNum, ScaleDen);
  Out->BorderWidth256    = SharkyScaleI32 (512, ScaleNum, ScaleDen);  /* 2.0 px */
  Out->BorderSelWidth256 = SharkyScaleI32 (896, ScaleNum, ScaleDen);  /* 3.5 px */
  if (Out->BorderWidth256 < 256)    { Out->BorderWidth256 = 256; }
  if (Out->BorderSelWidth256 < 512) { Out->BorderSelWidth256 = 512; }
}

/* ---------- Card, Segmented Utility Capsule, and Countdown Strip Drawing ---------- */

static inline void
SharkyDrawPrimaryCard (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                Index,
  sharky_u32                IsSelected,
  sharky_u32                IsDefault
  )
{
  const SHARKY_RECT            *R = &L->CardRect[Index];
  const SHARKY_MENU_ENTRY_DESC *E = &L->Spec.Items[Index];
  sharky_u32 AccentHex = (E->AccentHex != 0u) ? E->AccentHex : SharkyDefaultAccentForIcon (E->Icon);

  if (IsSelected) {
    SharkyDrawAstralCard (
      Fb, R->X, R->Y, R->W, R->H,
      L->CardRadius256, L->BorderSelWidth256, L->GlowPadPx, 1u, 1u,
      0x1E264Cu, 0x141A38u, 158u, 178u
      );
  } else {
    SharkyDrawAstralCard (
      Fb, R->X, R->Y, R->W, R->H,
      L->CardRadius256, L->BorderWidth256, L->GlowPadPx, 0u, 0u,
      0x12162Eu, 0x0D1024u, 148u, 168u
      );
  }

  /* Left OS Icon */
  sharky_i32 IconSz = (R->H * 42) / 100;
  sharky_i32 MaxIcon = SharkyScaleI32 (102, L->ScaleNum, L->ScaleDen);
  if (IconSz > MaxIcon) { IconSz = MaxIcon; }
  if (IconSz < 24)      { IconSz = 24; }
  sharky_i32 IconCx = R->X + SharkyScaleI32 (124, L->ScaleNum, L->ScaleDen);
  sharky_i32 IconCy = R->Y + R->H / 2;
  SharkyDrawVectorIcon (Fb, E->Icon, IconCx, IconCy, IconSz, AccentHex, IsSelected);

  /* Far-right Astral Radio Checkmark */
  sharky_i32 RadioDiam = SharkyScaleI32 (54, L->ScaleNum, L->ScaleDen);
  if (RadioDiam > R->H / 2) { RadioDiam = R->H / 2; }
  sharky_i32 RadioCx = R->X + R->W - SharkyScaleI32 (84, L->ScaleNum, L->ScaleDen);
  SharkyDrawRadioIndicator (Fb, RadioCx, IconCy, RadioDiam, IsSelected);

  /* Title + Inline [✦ 默认] Badge + Subtitle */
  sharky_i32 TxX    = R->X + SharkyScaleI32 (216, L->ScaleNum, L->ScaleDen);
  sharky_i32 MaxTxW = (RadioCx - RadioDiam / 2 - SharkyScaleI32 (32, L->ScaleNum, L->ScaleDen)) - TxX;
  sharky_u32 TxHex  = IsSelected ? SHARKY_COL_CARD_SEL_TX  : SHARKY_COL_CARD_UNS_TX;
  sharky_u32 SubHex = IsSelected ? SHARKY_COL_CARD_SEL_SUB : SHARKY_COL_CARD_UNS_SUB;
  sharky_u32 NameNum = (L->ScaleNum * ((L->PrimaryCount <= 2u) ? 74u : 58u)) / 100u;

  const char *DefText = L->LangEn ? "DEFAULT" : "默认";
  sharky_i32 DefH   = SharkyScaleI32 (46, L->ScaleNum, L->ScaleDen);
  sharky_i32 StarR  = SharkyScaleI32 (11, L->ScaleNum, L->ScaleDen);
  sharky_u32 DefNum = (L->ScaleNum * 82u) / 100u;
  sharky_i32 DefTxW = SharkyMeasureUtf8ScaledPx (&gSharkyFontSm, DefText, DefNum, L->ScaleDen);
  sharky_i32 DefW   = SharkyScaleI32 (18, L->ScaleNum, L->ScaleDen) + StarR * 2 + SharkyScaleI32 (10, L->ScaleNum, L->ScaleDen) + DefTxW + SharkyScaleI32 (20, L->ScaleNum, L->ScaleDen);
  sharky_i32 DefGap = SharkyScaleI32 (24, L->ScaleNum, L->ScaleDen);
  sharky_i32 DefReserve = IsDefault ? (DefGap + DefW) : 0;

  sharky_i32 NameY = (E->Subtitle[0] != '\0') ? (R->Y + (R->H * 37) / 100) : IconCy;
  sharky_i32 SubY  = R->Y + (R->H * 67) / 100;
  sharky_i32 NameMaxW = MaxTxW - DefReserve;
  if (NameMaxW < 64) { NameMaxW = MaxTxW; }

  sharky_i32 DrawnNameW = SharkyDrawUtf8Text (Fb, &gSharkyFontLg, E->Label, TxX, NameY, NameMaxW, 0u,
                                              NameNum, L->ScaleDen, TxHex);

  if (IsDefault && (TxX + DrawnNameW + DefGap + DefW <= RadioCx - RadioDiam / 2 - 12)) {
    sharky_i32 DefX = TxX + DrawnNameW + DefGap;
    sharky_i32 DefY = NameY - DefH / 2;
    SharkyDrawGlassPillEx (
      Fb, DefX, DefY, DefW, DefH, DefH * 128, L->BorderWidth256,
      IsSelected ? 0x524A98u : 0x363466u, IsSelected ? 148u : 114u,
      IsSelected ? 0xC6AEFFu : 0x8480B8u, IsSelected ? 184u : 118u, 0u
      );
    sharky_i32 StarCx = DefX + SharkyScaleI32 (18, L->ScaleNum, L->ScaleDen) + StarR;
    SharkyDrawSparkle4 (Fb, StarCx, NameY, StarR, SHARKY_COL_GOLD_CORE, SHARKY_COL_GOLD_GLOW);
    sharky_i32 DefTxtX = StarCx + StarR + SharkyScaleI32 (10, L->ScaleNum, L->ScaleDen);
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, DefText, DefTxtX, NameY, DefTxW + 12, 0u,
                              DefNum, L->ScaleDen, IsSelected ? 0xFFF8E8u : 0xDCD8E8u);
  }

  if (E->Subtitle[0] != '\0') {
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, E->Subtitle, TxX, SubY, MaxTxW, 0u,
                              (L->ScaleNum * 96u) / 100u, L->ScaleDen, SubHex);
  }
}

static inline void
SharkyDrawUtilityCapsule (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                Selected
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || L == NULL || L->UtilityCount == 0u || L->UtilCapsuleRect.W <= 0) {
    return;
  }
  const SHARKY_RECT *C = &L->UtilCapsuleRect;
  SharkyDrawAstralCard (
    Fb, C->X, C->Y, C->W, C->H,
    C->H * 128, L->BorderWidth256, 4, 0u, 0u,
    0x141934u, 0x0E1226u, 148u, 174u
    );

  sharky_i32 Inset = SharkyScaleI32 (10, L->ScaleNum, L->ScaleDen);
  if (Inset < 3) { Inset = 3; }
  sharky_i32 SepH = (C->H * 42) / 100;
  sharky_i32 SepW = SharkyScaleI32 (2, L->ScaleNum, L->ScaleDen);
  if (SepW < 1) { SepW = 1; }
  sharky_i32 SepY = C->Y + (C->H - SepH) / 2;

  sharky_u32 UIdx = 0u;
  for (sharky_u32 i = 0u; i < L->ItemCount; i++) {
    if (L->Spec.Items[i].Role != SharkyRoleUtility) { continue; }
    const SHARKY_RECT            *R = &L->CardRect[i];
    const SHARKY_MENU_ENTRY_DESC *E = &L->Spec.Items[i];
    sharky_u32 IsSel = (i == Selected) ? 1u : 0u;
    sharky_u32 AccentHex = (E->AccentHex != 0u) ? E->AccentHex : SharkyDefaultAccentForIcon (E->Icon);

    if (UIdx > 0u) {
      SharkyFillRectAlpha (Fb, R->X - SepW / 2, SepY, SepW, SepH, 0x9AA8E0u, 88u);
    }

    if (IsSel) {
      sharky_i32 Hx = R->X + Inset, Hy = R->Y + Inset;
      sharky_i32 Hw = R->W - 2 * Inset, Hh = R->H - 2 * Inset;
      SharkyDrawGlassPillEx (
        Fb, Hx, Hy, Hw, Hh, Hh * 128, L->BorderSelWidth256,
        0x2C366Cu, 194u, SHARKY_COL_CYAN, 242u, 1u
        );
    }

    sharky_i32 IconSz = SharkyScaleI32 (34, L->ScaleNum, L->ScaleDen);
    sharky_i32 Gap    = SharkyScaleI32 (16, L->ScaleNum, L->ScaleDen);
    sharky_u32 TxtNum = (L->ScaleNum * 96u) / 100u;
    sharky_i32 TextW  = SharkyMeasureUtf8ScaledPx (&gSharkyFontSm, E->Label, TxtNum, L->ScaleDen);
    sharky_i32 MaxW   = R->W - SharkyScaleI32 (32, L->ScaleNum, L->ScaleDen);
    if (TextW > MaxW - IconSz - Gap) { TextW = MaxW - IconSz - Gap; }
    if (TextW < 16) { TextW = 16; }

    sharky_i32 GroupW = IconSz + Gap + TextW;
    sharky_i32 StartX = R->X + (R->W - GroupW) / 2;
    sharky_i32 MidY   = R->Y + R->H / 2;
    SharkyDrawVectorIcon (Fb, E->Icon, StartX + IconSz / 2, MidY, IconSz, AccentHex, IsSel);
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, E->Label, StartX + IconSz + Gap, MidY, TextW + 12, 0u,
                              TxtNum, L->ScaleDen, IsSel ? 0xFFFFFFu : 0xD8E0F6u);
    UIdx++;
  }
}

static inline void
SharkyDrawStatusStripEx (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                ProgressPermille,
  const char               *StatusText,
  sharky_u32                StatusColorHex
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || L == NULL) { return; }
  const SHARKY_RECT *S = &L->StatusBounds;
  SharkyFillBgRect (Fb, S->X, S->Y, S->W, S->H);

  /* Inset by 5px horizontally & vertically (>= unselected AstralCard Pad=4) so zero pixels escape StatusBounds */
  sharky_i32 Pad = 5;
  sharky_i32 PillX = S->X + Pad;
  sharky_i32 PillY = S->Y + Pad;
  sharky_i32 PillW = S->W - 2 * Pad;
  sharky_i32 PillH = S->H - 2 * Pad;
  sharky_i32 Cy    = S->Y + S->H / 2;
  if (PillW <= 24 || PillH <= 16) { return; }

  sharky_i32 RingDiam = SharkyScaleI32 (56, L->ScaleNum, L->ScaleDen);
  if (RingDiam > PillH - 16) { RingDiam = PillH - 16; }
  if (RingDiam < 18)         { RingDiam = 18; }

  if (ProgressPermille > 0u) {
    char DigitBuf[8];
    const char *Rest = StatusText;
    DigitBuf[0] = '\0';
    if (StatusText != NULL && StatusText[0] >= '0' && StatusText[0] <= '9') {
      sharky_u32 k = 0u;
      while (StatusText[k] >= '0' && StatusText[k] <= '9' && k < 3u) {
        DigitBuf[k] = StatusText[k];
        k++;
      }
      DigitBuf[k] = '\0';
      Rest = StatusText + k;
      while (*Rest == ' ') { Rest++; }
    } else {
      sharky_u32 EstSec = (ProgressPermille + 199u) / 200u;
      if (EstSec < 1u) { EstSec = 1u; }
      if (EstSec > 9u) { EstSec = 9u; }
      DigitBuf[0] = (char)('0' + EstSec);
      DigitBuf[1] = '\0';
    }

    SharkyDrawAstralCard (
      Fb, PillX, PillY, PillW, PillH,
      PillH * 128, L->BorderWidth256, 4, 0u, 0u,
      0x12162Eu, 0x0C1022u, 158u, 184u
      );

    if (Rest == NULL || Rest[0] == '\0') {
      SharkyDrawCountdownRing (Fb, PillX + PillW / 2, Cy, RingDiam, ProgressPermille, DigitBuf, L->ScaleNum, L->ScaleDen);
      return;
    }

    char LeftPart[SHARKY_MENU_TEXT_MAX], RightPart[SHARKY_MENU_TEXT_MAX];
    LeftPart[0] = '\0'; RightPart[0] = '\0';
    sharky_u32 BarPos = 0u;
    while (Rest[BarPos] != '\0' && Rest[BarPos] != '|') { BarPos++; }
    if (Rest[BarPos] == '|') {
      sharky_u32 LEnd = BarPos;
      while (LEnd > 0u && Rest[LEnd - 1u] == ' ') { LEnd--; }
      if (LEnd >= sizeof (LeftPart)) { LEnd = sizeof (LeftPart) - 1u; }
      for (sharky_u32 k = 0u; k < LEnd; k++) { LeftPart[k] = Rest[k]; }
      LeftPart[LEnd] = '\0';
      const char *Rp = Rest + BarPos + 1u;
      while (*Rp == ' ') { Rp++; }
      SharkyCopyUtf8 (RightPart, sizeof (RightPart), Rp);
    } else {
      SharkyCopyUtf8 (LeftPart, sizeof (LeftPart), Rest);
    }

    sharky_u32 TxtNum  = (L->ScaleNum * 90u) / 100u;
    sharky_i32 RingCx  = PillX + SharkyScaleI32 (52, L->ScaleNum, L->ScaleDen);
    sharky_i32 RingGap = SharkyScaleI32 (22, L->ScaleNum, L->ScaleDen);
    sharky_i32 SepPad  = SharkyScaleI32 (22, L->ScaleNum, L->ScaleDen);
    sharky_i32 SepW    = SharkyScaleI32 (2,  L->ScaleNum, L->ScaleDen);
    if (SepW < 1) { SepW = 1; }
    sharky_i32 SepH    = SharkyScaleI32 (26, L->ScaleNum, L->ScaleDen);

    SharkyDrawCountdownRing (Fb, RingCx, Cy, RingDiam, ProgressPermille, DigitBuf, L->ScaleNum, L->ScaleDen);
    sharky_i32 CurX = RingCx + RingDiam / 2 + RingGap;
    sharky_i32 RightLim = PillX + PillW - SharkyScaleI32 (24, L->ScaleNum, L->ScaleDen);
    sharky_u32 PrimaryCol = (StatusColorHex != 0u) ? StatusColorHex : SHARKY_COL_STATUS_TX;

    if (CurX < RightLim) {
      CurX += SharkyDrawUtf8Text (Fb, &gSharkyFontSm, LeftPart, CurX, Cy, RightLim - CurX, 0u,
                                  TxtNum, L->ScaleDen, PrimaryCol);
    }
    if (RightPart[0] != '\0' && CurX + SepPad + SepW + 24 < RightLim) {
      CurX += SepPad;
      SharkyFillRectAlpha (Fb, CurX, Cy - SepH / 2, SepW, SepH, 0xAABBEEu, 96u);
      CurX += SepW + SepPad;
      (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, RightPart, CurX, Cy, RightLim - CurX, 0u,
                                (L->ScaleNum * 88u) / 100u, L->ScaleDen, SHARKY_COL_STATUS_MUTED);
    }
    return;
  }

  if (StatusText != NULL && StatusText[0] != '\0') {
    SharkyDrawAstralCard (
      Fb, PillX, PillY, PillW, PillH,
      PillH * 128, L->BorderWidth256, 4, 0u, 0u,
      0x12162Eu, 0x0C1022u, 158u, 184u
      );
    sharky_u32 TxtNum = (L->ScaleNum * 92u) / 100u;
    sharky_u32 Col = (StatusColorHex != 0u) ? StatusColorHex : SHARKY_COL_STATUS_TX;
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, StatusText, PillX + 16, Cy, PillW - 32, 1u,
                              TxtNum, L->ScaleDen, Col);
  }
}

/* ---------- Public Render & Dirty-Rect API ---------- */

static inline void
SharkyMenuClearFramebuffer (const SHARKY_FB *Fb)
{
  if (Fb == NULL || Fb->Pixels == NULL || Fb->Height == 0u || Fb->Stride == 0u) { return; }
  sharky_usize TotalPixels = (sharky_usize)Fb->Height * (sharky_usize)Fb->Stride;
  for (sharky_usize i = 0u; i < TotalPixels; i++) { Fb->Pixels[i] = 0x00000000u; }
}

static inline void
SharkyMenuRenderInteractive (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                Selected,
  sharky_u32                DefaultIndex,
  sharky_u32                ProgressPermille,
  const char               *StatusText,
  sharky_u32                StatusColorHex,
  SHARKY_RECT              *OutDirtyRect
  )
{
  if (OutDirtyRect != NULL) {
    OutDirtyRect->X = 0; OutDirtyRect->Y = 0; OutDirtyRect->W = 0; OutDirtyRect->H = 0;
  }
  if (Fb == NULL || Fb->Pixels == NULL || L == NULL) { return; }
  sharky_u32 Count = L->ItemCount;
  if (Count == 0u || Count > SHARKY_MENU_MAX_ITEMS) { Count = SHARKY_MENU_ITEM_COUNT; }
  if (Selected >= Count) { Selected = 0u; }

  SharkyFillBgRect (Fb, L->CardsBounds.X, L->CardsBounds.Y, L->CardsBounds.W, L->CardsBounds.H);

  for (sharky_u32 i = 0u; i < Count; i++) {
    if (L->Spec.Items[i].Role != SharkyRolePrimary) { continue; }
    SharkyDrawPrimaryCard (Fb, L, i, (i == Selected) ? 1u : 0u, (i == DefaultIndex) ? 1u : 0u);
  }
  SharkyDrawUtilityCapsule (Fb, L, Selected);

  sharky_u32 EffProg = (L->Spec.Items[Selected].Role == SharkyRolePrimary) ? ProgressPermille : 0u;
  SharkyDrawStatusStripEx (Fb, L, EffProg, StatusText, StatusColorHex);

  if (OutDirtyRect != NULL) {
    *OutDirtyRect = L->CardsBounds;
    SharkyRectUnion (OutDirtyRect, &L->StatusBounds);
  }
}

static inline void
SharkyMenuUpdateCountdown (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                ProgressPermille,
  const char               *StatusText,
  sharky_u32                StatusColorHex,
  SHARKY_RECT              *OutDirtyRect
  )
{
  if (OutDirtyRect != NULL) {
    OutDirtyRect->X = 0; OutDirtyRect->Y = 0; OutDirtyRect->W = 0; OutDirtyRect->H = 0;
  }
  if (Fb == NULL || Fb->Pixels == NULL || L == NULL) { return; }
  SharkyDrawStatusStripEx (Fb, L, ProgressPermille, StatusText, StatusColorHex);
  if (OutDirtyRect != NULL) {
    *OutDirtyRect = L->StatusBounds;
  }
}

static inline void
SharkyMenuUpdateHairline (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                Selected,
  sharky_u32                ProgressPermille,
  SHARKY_RECT              *OutDirtyRect
  )
{
  if (OutDirtyRect != NULL) {
    OutDirtyRect->X = 0; OutDirtyRect->Y = 0; OutDirtyRect->W = 0; OutDirtyRect->H = 0;
  }
  if (Fb == NULL || Fb->Pixels == NULL || L == NULL) { return; }
  sharky_u32 Count = L->ItemCount;
  if (Count == 0u || Count > SHARKY_MENU_MAX_ITEMS) { return; }
  if (Selected >= Count) { Selected = 0u; }
  if (L->Spec.Items[Selected].Role == SharkyRoleUtility) { return; }
  SharkyMenuUpdateCountdown (Fb, L, ProgressPermille, NULL, SHARKY_COL_STATUS_TX, OutDirtyRect);
}

static inline void
SharkyMenuRenderRich (
  const SHARKY_FB        *Fb,
  const SHARKY_MENU_SPEC *Spec,
  sharky_u32              Selected,
  sharky_u32              DefaultIndex,
  sharky_u32              ProgressPermille,
  const char             *StatusText,
  sharky_u32              StatusColorHex,
  SHARKY_MENU_LAYOUT     *OutLayout
  )
{
  if (Fb == NULL || Fb->Pixels == NULL || Fb->Width == 0u || Fb->Height == 0u || Fb->Stride < Fb->Width) {
    return;
  }
  SHARKY_MENU_LAYOUT Local;
  SHARKY_MENU_LAYOUT *L = (OutLayout != NULL) ? OutLayout : &Local;
  SharkyComputeLayoutRich (Fb->Width, Fb->Height, Spec, L);

  /* 1. Full-screen high-res Starlight starry-night wallpaper */
  SharkyFillBgRect (Fb, 0, 0, (sharky_i32)Fb->Width, (sharky_i32)Fb->Height);

  /* 2. Eyebrow Row: ✦ 小米平板 6S Pro  +  optional right-aligned HH:MM */
  {
    sharky_i32 SpRad = SharkyScaleI32 (16, L->ScaleNum, L->ScaleDen);
    if (SpRad < 5) { SpRad = 5; }
    SharkyDrawSparkle4 (Fb, L->ColX + SpRad + 2, L->EyebrowCenterY, SpRad, 0xF0F8FFu, SHARKY_COL_CYAN);
    sharky_u32 EyeNum = (L->ScaleNum * 92u) / 100u;
    sharky_i32 EyeX = L->ColX + SpRad * 2 + SharkyScaleI32 (16, L->ScaleNum, L->ScaleDen);
    sharky_i32 EyeMaxW = L->ColW - (EyeX - L->ColX) - SharkyScaleI32 (140, L->ScaleNum, L->ScaleDen);
    if (EyeMaxW > 40 && L->Spec.Eyebrow[0] != '\0') {
      (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, L->Spec.Eyebrow, EyeX, L->EyebrowCenterY,
                                EyeMaxW, 0u, EyeNum, L->ScaleDen, SHARKY_COL_EYEBROW);
    }
    if (L->Spec.ClockText[0] != '\0') {
      sharky_i32 ClkW = SharkyMeasureUtf8ScaledPx (&gSharkyFontSm, L->Spec.ClockText, EyeNum, L->ScaleDen);
      sharky_i32 ClkX = L->ColX + L->ColW - ClkW;
      if (ClkX > EyeX + 40) {
        (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, L->Spec.ClockText, ClkX, L->EyebrowCenterY,
                                  ClkW + 12, 0u, EyeNum, L->ScaleDen, 0xBACAF2u);
      }
    }
  }

  /* 3. Hero Title + Astral Cyan->Violet Accent Hairline + Gold Sparkle Node */
  {
    sharky_i32 TitleCy = L->TitleRect.Y + L->TitleRect.H / 2;
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontLg, L->Spec.Title, L->TitleRect.X, TitleCy,
                              L->TitleRect.W, 0u, (L->ScaleNum * 108u) / 100u, L->ScaleDen, SHARKY_COL_TITLE);
    sharky_i32 LnLen = SharkyScaleI32 (420, L->ScaleNum, L->ScaleDen);
    if (LnLen > L->ColW) { LnLen = L->ColW; }
    sharky_i32 LnThk = SharkyScaleI32 (4, L->ScaleNum, L->ScaleDen);
    if (LnThk < 2) { LnThk = 2; }
    SharkyDrawAstralHairline (Fb, L->ColX, L->AccentLineY, LnLen, LnThk);
    sharky_i32 TipR = SharkyScaleI32 (9, L->ScaleNum, L->ScaleDen);
    if (TipR < 4) { TipR = 4; }
    SharkyDrawSparkle4 (Fb, L->ColX + 4, L->AccentLineY + LnThk / 2, TipR, SHARKY_COL_GOLD_CORE, SHARKY_COL_GOLD_GLOW);
  }

  /* 4. Live Hardware Telemetry Line */
  if (L->Spec.HwInfo[0] != '\0') {
    (void)SharkyDrawUtf8Text (Fb, &gSharkyFontSm, L->Spec.HwInfo, L->HwPillRect.X,
                              L->HwPillRect.Y + L->HwPillRect.H / 2, L->HwPillRect.W, 0u,
                              (L->ScaleNum * 94u) / 100u, L->ScaleDen, SHARKY_COL_HW_TX);
  }

  /* 5. Interactive Astral Glass OS Cards + Utility Capsule + Circular Countdown Ring */
  SharkyMenuRenderInteractive (Fb, L, Selected, DefaultIndex, ProgressPermille, StatusText, StatusColorHex, NULL);

  /* 6. Bottom-Left Compact Outlined Keycap Legend */
  SharkyDrawKeycapLegend (Fb, L);
}

/* ---------- Backward-Compatible Legacy Wrappers ---------- */

static inline SHARKY_ICON_KIND
SharkyInferIconFromLabel (const char *Lbl)
{
  if (Lbl == NULL) { return SharkyIconGeneric; }
  char C0 = Lbl[0];
  if (C0 >= 'A' && C0 <= 'Z') { C0 = (char)(C0 + 32); }
  if (C0 == 'w') { return SharkyIconWindows; }
  if (C0 == 'h' || C0 == 'a') { return SharkyIconHyperOs; }
  if (C0 == 'f') { return SharkyIconFastboot; }
  if (C0 == 'p' || C0 == 's') { return SharkyIconPower; }
  return SharkyIconLinux;
}

static inline void
SharkyMenuRenderCards (
  const SHARKY_FB          *Fb,
  const SHARKY_MENU_LAYOUT *L,
  sharky_u32                Selected,
  sharky_u32                ProgressPermille
  )
{
  SharkyMenuRenderInteractive (Fb, L, Selected, 0xFFFFFFFFu, ProgressPermille, NULL, 0u, NULL);
}

static inline void
SharkyMenuRenderDynamic (
  const SHARKY_FB    *Fb,
  sharky_u32          ItemCount,
  const char *const  *Labels,
  sharky_u32          Selected,
  sharky_u32          ProgressPermille,
  SHARKY_MENU_LAYOUT *OutLayout
  )
{
  SHARKY_MENU_SPEC Spec;
  SharkyInitMenuSpec (&Spec, 1u);
  if (ItemCount == 0u) { ItemCount = 1u; }
  if (ItemCount > SHARKY_MENU_MAX_ITEMS) { ItemCount = SHARKY_MENU_MAX_ITEMS; }
  Spec.ItemCount = ItemCount;
  for (sharky_u32 i = 0u; i < ItemCount; i++) {
    const char *Lbl = (Labels != NULL && Labels[i] != NULL) ? Labels[i] : "";
    SharkyCopyUtf8 (Spec.Items[i].Label, sizeof (Spec.Items[i].Label), Lbl);
    Spec.Items[i].Icon = SharkyInferIconFromLabel (Lbl);
    Spec.Items[i].Role = SharkyRolePrimary;
    Spec.Items[i].Shortcut = (i < 6u) ? (sharky_u8)('1' + i) : 0u;
  }
  SharkyMenuRenderRich (Fb, &Spec, Selected, 0xFFFFFFFFu, ProgressPermille, NULL, 0u, OutLayout);
}

static inline void
SharkyMenuRenderFull (
  const SHARKY_FB    *Fb,
  sharky_u32          Selected,
  sharky_u32          ProgressPermille,
  SHARKY_MENU_LAYOUT *OutLayout
  )
{
  static const char *const DefaultLabels[2] = { "Windows 11", "Fastboot" };
  SharkyMenuRenderDynamic (Fb, 2u, DefaultLabels, Selected, ProgressPermille, OutLayout);
}

#endif /* SHARKY_BOOT_MENU_H */
