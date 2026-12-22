# No Compass in Dialogue (SKSE)

Hides the compass while you are in dialogue. Does not edit or ship `hudmenu.swf`.

One DLL for Skyrim SE 1.5.97, AE 1.6.x and VR. Skyrim LE (2011, 32-bit) is not supported.

**Requirements:** SKSE for your game version, and Address Library for SKSE Plugins (VR: the VR version).

**Install:** install the zip with a mod manager. Remove any mod that hides the compass by replacing `hudmenu.swf`.

**How it works:** the HUD shows an element in dialogue only if it has a `DialogueMode` property. The plugin deletes
that property from the compass in memory, so the game's own HUD code hides and restores it.

- The shout meter is in the same container as the compass, so it is hidden in dialogue too.
- HUDs that move the compass out of `HUDMovieBaseInstance.CompassShoutMeterHolder` are left alone.

**Log:** `Documents/My Games/<your Skyrim folder>/SKSE/NoCompassInDialogue.log`. After the first dialogue it should say
`Compass DialogueMode removed: true`.
