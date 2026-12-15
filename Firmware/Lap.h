#pragma once

// Reject partial numbers such as "80.5" instead of silently truncating them.
inline int parseLap(const char *text) {
  if (!text || !*text) return 0;
  int seconds = 0;
  for (; *text; ++text) {
    if (*text < '0' || *text > '9') return 0;
    seconds = seconds * 10 + (*text - '0');
    if (seconds > 223) return 0;
  }
  return seconds >= 53 ? seconds : 0;
}
