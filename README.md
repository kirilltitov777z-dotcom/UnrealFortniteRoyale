# eco

A small top-down battle royale for Android and desktop, made in Unreal Engine 4.27.

The UI is built in C++ with UMG and follows the familiar battle-royale layout: tabs for
skins and swords, an item list with buy/equip buttons, an ECO balance and a settings tab.

## What is in the project

- `FortniteGameInstance` — wallet, purchases, equipped cosmetics and saved settings.
- `FortniteCosmetics` — 12 character skins and 6 sword skins. The sword replaces the pickaxe.
- `FortniteMenuWidget` — UMG menu: SKINS / SWORDS / SETTINGS tabs, shop cards, sliders.
- `FortniteGraphicsSettings` — scalability level, frame rate limit, shadows, bloom, outlines.
- `FortniteArenaGameMode` and `FortniteFighter` — 10 fighters, shrinking ring, bot AI,
  elimination placement and ECO reward at the end of a match.

## Economy

`eco` is the currency. Placement reward: 1st 300, 2nd 220, 3rd 160, 4th 120, 5th 90,
6th–10th 60, below that 25. Progress is stored in a local save slot.

## Controls

- `WASD` — move
- `B` — open shop
- `F1` — open settings

Touch controls are prepared through the input settings; the arena reads `MoveX` / `MoveY`
axis values, so a mobile joystick can feed the same bindings.

## Building

Unreal Engine is distributed through the Epic Games launcher and requires an Epic account.
There is no public GitHub-hosted runner with UE installed, so the build workflow uses a
self-hosted runner with UE 4.27:

1. Set repository variable `UE_ROOT` to your engine folder, for example
   `C:/Program Files/Epic Games/UE_4.27`.
2. Run **Build eco APK**.
3. The APK appears in the `eco-apk` artifact.

The same project can be packaged directly from the editor:
`File > Package Project > Android`.

## Notes

Internal C++ class names keep the `FortniteRoyale` prefix for compatibility with the
original prototype. The player-facing title is `eco` in lowercase.
