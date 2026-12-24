/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025 Chris Rizzitello <sithlord48@gmail.com>
 * SPDX-FileCopyrightText: (C) 2012 - 2016 Synergy App Ltd
 * SPDX-FileCopyrightText: (C) 2011 Nick Bolton
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 * Modified 2026-12-24 by saburahu for JIS yen translation. OpenSSL exception retained.
 */

#include "OSXKeyStateTests.h"

#include "base/EventQueue.h"
#include "platform/OSXJisKey.h"

#define SHIFT_ID_L kKeyShift_L
#define SHIFT_ID_R kKeyShift_R
#define SHIFT_BUTTON 57
#define A_CHAR_ID 0x00000061
#define A_CHAR_BUTTON 001

void OSXKeyStateTests::initTestCase()
{
  m_arch.init();
  m_log.setFilter(LogLevel::Level::Verbose);
}

void OSXKeyStateTests::mapModifiersFromOSX_OSXMask()
{
  deskflow::KeyMap keyMap;
  EventQueue eventQueue;
  OSXKeyState keyState(&eventQueue, keyMap, {"en"}, true);

  KeyModifierMask outMask = 0;

  uint32_t shiftMask = 0 | kCGEventFlagMaskShift;
  outMask = keyState.mapModifiersFromOSX(shiftMask);
  QCOMPARE(outMask, KeyModifierShift);

  uint32_t ctrlMask = 0 | kCGEventFlagMaskControl;
  outMask = keyState.mapModifiersFromOSX(ctrlMask);
  QCOMPARE(outMask, KeyModifierControl);

  uint32_t altMask = 0 | kCGEventFlagMaskAlternate;
  outMask = keyState.mapModifiersFromOSX(altMask);
  QCOMPARE(outMask, KeyModifierAlt);

  uint32_t cmdMask = 0 | kCGEventFlagMaskCommand;
  outMask = keyState.mapModifiersFromOSX(cmdMask);
  QCOMPARE(outMask, KeyModifierSuper);

  uint32_t capsMask = 0 | kCGEventFlagMaskAlphaShift;
  outMask = keyState.mapModifiersFromOSX(capsMask);
  QCOMPARE(outMask, KeyModifierCapsLock);

  uint32_t numMask = 0 | kCGEventFlagMaskNumericPad;
  outMask = keyState.mapModifiersFromOSX(numMask);
  QCOMPARE(outMask, KeyModifierNumLock);
}

void OSXKeyStateTests::jisYen()
{
  using deskflow::normalizeJisYen;
  QCOMPARE(normalizeJisYen(kVK_JIS_Yen, 1, 0x00a5), UniChar(0x005c));
  QCOMPARE(normalizeJisYen(kVK_JIS_Yen, 2, 0x00a5), UniChar(0x00a5));
  QCOMPARE(normalizeJisYen(kVK_ANSI_Backslash, 1, 0x00a5), UniChar(0x00a5));
  for (UniChar ch : {0x005c, 0x007c, 0x0040, 0x0023, 0x00a7, 0x00b1, 0x005b, 0x005d}) {
    QCOMPARE(normalizeJisYen(kVK_JIS_Yen, 1, ch), ch);
  }
}

void OSXKeyStateTests::jisEvents()
{
  deskflow::KeyMap keyMap;
  EventQueue eventQueue;
  OSXKeyState state(&eventQueue, keyMap, {"en"}, true);
  auto check = [&](CGKeyCode code, CGEventFlags flags, KeyID expected) {
    OSXKeyState::KeyIDs ids;
    for (int phase = 0; phase < 3; ++phase) {
      auto event = CGEventCreateKeyboardEvent(nullptr, code, phase != 2);
      QVERIFY(event);
      CGEventSetFlags(event, phase == 2 ? 0 : flags);
      CGEventSetIntegerValueField(event, kCGKeyboardEventAutorepeat, phase == 1);
      KeyModifierMask mask = 0;
      auto button = state.mapKeyFromEvent(ids, &mask, event);
      CFRelease(event);
      QCOMPARE(button, KeyButton(code + 1));
      QCOMPARE(ids.size(), size_t(1));
      QCOMPARE(ids.front(), phase == 2 ? kKeyNone : expected);
    }
  };
  check(kVK_JIS_Eisu, 0, kKeyZenkaku);
  check(kVK_JIS_Kana, 0, kKeyHenkan);
  AutoTISInputSourceRef source(TISCopyCurrentKeyboardLayoutInputSource(), CFRelease);
  if (!source)
    QSKIP("No keyboard layout");
  auto id = TISGetInputSourceProperty(source.get(), kTISPropertyInputSourceID);
  if (!id || !(CFEqual(id, CFSTR("com.apple.keylayout.US")) ||
               CFEqual(id, CFSTR("com.apple.keylayout.USInternational-PC")) ||
               CFEqual(id, CFSTR("com.apple.keylayout.ABC"))))
    QSKIP("Select ABC, US or US International PC for punctuation checks");
  const auto type = KBGetLayoutType(LMGetKbdType());
  if (type != kKeyboardJIS && type != kKeyboardANSI)
    QSKIP("Requires JIS or ANSI keyboard");
  const CGKeyCode code = type == kKeyboardJIS ? int(kVK_JIS_Yen) : int(kVK_ANSI_Backslash);
  check(code, 0, 0x005c);
  check(code, kCGEventFlagMaskShift, 0x007c);
}

void OSXKeyStateTests::fakePollShift()
{
  deskflow::KeyMap keyMap;
  EventQueue eventQueue;
  OSXKeyState keyState(&eventQueue, keyMap, {"en"}, true);
  keyState.updateKeyMap();

  keyState.fakeKeyDown(SHIFT_ID_L, 0, 1, "en");
  QVERIFY(isKeyPressed(keyState, SHIFT_BUTTON));

  keyState.fakeKeyUp(1);
  QVERIFY(!isKeyPressed(keyState, SHIFT_BUTTON));

  keyState.fakeKeyDown(SHIFT_ID_R, 0, 2, "en");
  QVERIFY(isKeyPressed(keyState, SHIFT_BUTTON));

  keyState.fakeKeyUp(2);
  QVERIFY(!isKeyPressed(keyState, SHIFT_BUTTON));
}

void OSXKeyStateTests::fakePollChar()
{
  deskflow::KeyMap keyMap;
  EventQueue eventQueue;
  OSXKeyState keyState(&eventQueue, keyMap, {"en"}, true);
  keyState.updateKeyMap();

  keyState.fakeKeyDown(A_CHAR_ID, 0, 1, "en");
  QVERIFY(isKeyPressed(keyState, A_CHAR_BUTTON));

  keyState.fakeKeyUp(1);
  QVERIFY(!isKeyPressed(keyState, A_CHAR_BUTTON));

  // HACK: delete the key in case it was typed into a text editor.
  // we should really set focus to an invisible window.
  keyState.fakeKeyDown(kKeyBackSpace, 0, 2, "en");
  keyState.fakeKeyUp(2);
}

void OSXKeyStateTests::fakePollCharWithModifier()
{
  deskflow::KeyMap keyMap;
  EventQueue eventQueue;
  OSXKeyState keyState(&eventQueue, keyMap, {"en"}, true);
  keyState.updateKeyMap();

  keyState.fakeKeyDown(A_CHAR_ID, KeyModifierShift, 1, "en");
  QVERIFY(isKeyPressed(keyState, A_CHAR_BUTTON));

  keyState.fakeKeyUp(1);
  QVERIFY(!isKeyPressed(keyState, A_CHAR_BUTTON));

  // HACK: delete the key in case it was typed into a text editor.
  // we should really set focus to an invisible window.
  keyState.fakeKeyDown(kKeyBackSpace, 0, 2, "en");
  keyState.fakeKeyUp(2);
}

bool OSXKeyStateTests::isKeyPressed(const OSXKeyState &keyState, KeyButton button)
{
  // HACK: allow os to realize key state changes.
  Arch::sleep(.2);

  IKeyState::KeyButtonSet pressed;
  keyState.pollPressedKeys(pressed);

  IKeyState::KeyButtonSet::const_iterator it;
  for (it = pressed.begin(); it != pressed.end(); ++it) {
    LOG_DEBUG("checking key %d", *it);
    if (*it == button) {
      return true;
    }
  }
  return false;
}

QTEST_MAIN(OSXKeyStateTests)
