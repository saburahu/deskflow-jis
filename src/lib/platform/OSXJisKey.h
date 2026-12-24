// SPDX-FileCopyrightText: 2026 saburahu
// SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
#pragma once

#include <Carbon/Carbon.h>

namespace deskflow {

// Preserve layout-specific punctuation and multi-character dead-key output.
constexpr UniChar normalizeJisYen(uint32_t key, UniCharCount count, UniChar ch)
{
  return key == kVK_JIS_Yen && count == 1 && ch == 0x00a5 ? 0x005c : ch;
}

} // namespace deskflow
