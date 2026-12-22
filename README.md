# No Compass in Dialogue (SKSE)

Hides the compass, and the quest list from Compass Navigation Overhaul, while you are in dialogue. Both come back
afterwards. Does not edit or ship `hudmenu.swf`.

## Supported game versions

One DLL for all of these:

| Edition | Versions |
|---|---|
| Special Edition (SE) | 1.5.3, 1.5.16, 1.5.23, 1.5.39, 1.5.50, 1.5.53, 1.5.62, 1.5.73, 1.5.80, 1.5.97 |
| Anniversary Edition (AE), Steam | 1.6.317, 1.6.318, 1.6.323, 1.6.342, 1.6.353, 1.6.629, 1.6.640, 1.6.1130, 1.6.1170, 1.7.99, 1.7.104 |
| AE, GOG | 1.6.659, 1.6.1170, 1.6.1179 |
| AE, Epic | 1.6.678 |
| VR | 1.4.15 |

These are the versions CommonLibSSE-NG supports. SKSE and Address Library must also exist for your exact version.

Not supported: Skyrim LE (2011, 32-bit) and SE 1.4.2 or older.

**Requirements:** SKSE for your game version, and Address Library for SKSE Plugins (VR: the VR version).

**Install:** install the zip with a mod manager. Remove any mod that hides the compass by replacing `hudmenu.swf`.

**How it works:** the HUD shows an element in dialogue only if it has a `DialogueMode` property. The plugin deletes
that property from the compass and the quest list in memory, so the game's own HUD code hides and restores them.

- The shout meter is in the same container as the compass, so it is hidden in dialogue too.
- Compass Navigation Overhaul is optional. Without it, only the compass is hidden.
- HUDs that move the compass out of `HUDMovieBaseInstance.CompassShoutMeterHolder` are left alone.

**Log:** `Documents/My Games/<your Skyrim folder>/SKSE/NoCompassInDialogue.log`. After the first dialogue it should say
`DialogueMode removed: true` for the compass, and for the quest list if you use Compass Navigation Overhaul.

**License:** GPL-3.0, see `LICENSE`. Built with [CommonLibSSE-NG](https://github.com/alandtse/CommonLibSSE-NG).
