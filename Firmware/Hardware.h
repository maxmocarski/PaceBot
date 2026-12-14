#pragma once
// Leave these at zero until the receiver, ESC and independent cutoff are verified.
// Widths are microseconds measured on THIS receiver. Forward may be below neutral.
constexpr bool enableDrive=false;
constexpr int neutralUs=0, forwardLimitUs=0;
constexpr int receiverPin=34, escPin=19;
constexpr int directionSign=forwardLimitUs>neutralUs?1:-1;
constexpr int spanUs=(forwardLimitUs-neutralUs)*directionSign;
static_assert(!enableDrive || (neutralUs>=1300 && neutralUs<=1700 &&
  forwardLimitUs>=900 && forwardLimitUs<=2100 && spanUs>=100 && spanUs<=500),
  "Set verified neutral and forward limit before enabling drive");
