# Discord Rich Presence

`Prospect_RPC` shows what you're doing in **The Cycle: Frontier** on your Discord profile. It follows you from the station to Fortuna III and back, with a rotating view of your progression, location, and match stats.

## Installation

1. Install `LoaderPack.zip` in your game's `Prospect\Binaries\Win64` folder.
2. Extract `DiscordPresence.zip` directly into `Prospect\Binaries\Win64\ue4ss\Mods`. Replace `mods.json` and `mods.txt` with the copies in the archive when prompted. The `Prospect_RPC` folder should sit alongside those files.
3. Open the Discord desktop client, then start the game with `Prospect.Client.Loader.exe`.

## At the station

The rotation starts when the station inventory has initialized. Discord keeps **At the station** and its elapsed timer while the mod switches the detail line and the small icon every **5 seconds**. A full cycle takes **25 seconds**.

| View | What Discord shows |
| --- | --- |
| Personal Quarters | Your quarters level |
| Currencies | Your K-Marks and Aurum balances |
| ICA | ICA level and XP progress |
| Korolev | Korolev level and XP progress |
| Osiris | Osiris level and XP progress |

Faction views show XP earned toward the next level. At level 20, they show total accumulated XP.

| Personal Quarters | Currencies |
| --- | --- |
| ![Discord activity showing Personal Quarters level 10](_assets/discord/station-quarters.png) | ![Discord activity showing K-Marks and Aurum balances](_assets/discord/station-currencies.png) |

| ICA progression |
| --- |
| ![Discord activity showing ICA level 19 and progress toward the next level](_assets/discord/station-ica.png) |

## During a drop

Clicking **Deploy** shows **Deploying on Fortuna III...**. Once the drop pod sequence starts and the map is known, the message uses the map name.

When the drop pod intro finishes, the mod sends the location immediately. The regular **5-second** loop cycles through **location → phase → stats**, for a full cycle of **15 seconds**. The map name, large map image, and elapsed timer stay on the card throughout the drop. The shipped mod has timing data for **Bright Sands**, **Crescent Falls**, and **Tharis Island**.

### Location and danger

| What the game has detected | What Discord shows |
| --- | --- |
| You're inside a named area that the game announces | The area's name and danger level, such as **Osiris Wildlife Preserve (High Danger)** |
| You've left the last tracked area and are between named areas | **Last seen at** followed by that area's name and danger level |
| The drop pod intro has ended and the mod has yet to detect a named area | **Last seen at their Drop Pod** |

If named areas overlap, the most recently entered area that you're still inside takes priority. The small map pin reflects the area's danger level.

| Inside a named area | Between named areas |
| --- | --- |
| ![Discord activity showing Osiris Wildlife Preserve and its High Danger rating](_assets/discord/match-location.png) | ![Discord activity showing the player's last known location at Oasis](_assets/discord/match-last-seen.png) |

### Match phase

The phase view shows how long the current phase has been active and how long remains before the next one. The mod listens for phase changes in the game and uses the map's durations in `Timings.json` for the countdown. The phase icon changes across **Dawn**, **Day**, **Dusk**, **Storm**, and **Peak**.

| Day → Dusk | Dusk → Storm |
| --- | --- |
| ![Discord activity showing how long Day has lasted and the countdown to Dusk](_assets/discord/match-day.png) | ![Discord activity showing how long Dusk has lasted and the countdown to Storm](_assets/discord/match-dusk.png) |

### Player stats

The stats view reads current and maximum health, stamina, and backpack weight. The numbers in parentheses show the current and maximum safe-pocket weight.

![Discord activity showing health, stamina, backpack weight, and safe-pocket weight](_assets/discord/match-stats.png)

## Menus and match results

Menu messages change with game events. They stay on the card until another event updates the presence.

| Event | What Discord shows |
| --- | --- |
| Initial load | **Entering Station...** |
| Deployment begins | **Deploying on Fortuna III...**, followed by **Deploying on &lt;map&gt;...** when the map is known |
| Successful extraction | **Extracted after &lt;duration&gt; with &lt;value&gt; K-Marks!** once the game reports the loot value. If the value is zero, the message ends with **without any loot...** |
| Death or leaving without extracting | **Returning to the Station... (Died after &lt;duration&gt;)** |

Once you're back in the station and your inventory finishes initializing, the station rotation starts again.

| Entering the station | Deploying to Crescent Falls |
| --- | --- |
| ![Discord activity showing Entering Station](_assets/discord/entering-station.png) | ![Discord activity showing deployment to Crescent Falls](_assets/discord/deploying.png) |

| Successful extraction | Returning after death |
| --- | --- |
| ![Discord activity showing the match duration and extracted loot value](_assets/discord/match-extracted.png) | ![Discord activity showing the return to station after death](_assets/discord/match-death.png) |

## How the Lua mod and DLL work together

- **`Prospect_RPC`** runs in UE4SS. Its Lua code reads game events and player data, builds the presence text, selects the icons, and passes updates to the DLL. It loads the DLL and its dependencies from the mod's `Libs` directory during login.
- **`Prospect.Discord.dll`** uses the Discord Social SDK to publish the activity. It supplies the game title, activity timer, Discord artwork, and **Wanna play?** button that links back to this repository. The DLL processes SDK callbacks on a background thread about every **250 ms**. The 5-second rotation is driven by Lua.
- **On normal exit**, the Lua mod calls the DLL to stop the callback thread and clear the activity.

The native bridge source is in [`src/Prospect.Discord/dllmain.cpp`](src/Prospect.Discord/dllmain.cpp). The Lua scripts and `Timings.json` ship in `DiscordPresence.zip`.
