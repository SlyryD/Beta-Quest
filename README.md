# Beta-Quest
Ocarina of Time, Beta Quest by mzxrules
Updated with some quality of life improvements mostly taken from OOT Rando.

## Build Notes

* Add a decompressed 1.0 version of Ocarina of Time named base.z64 into the roms folder

* Install the same toolchain used for TestRunnerSRL/OoT-Randomizer (described in [ASM/README.md](https://github.com/TestRunnerSRL/OoT-Randomizer/blob/Dev/ASM/README.md))

* Run `./scripts/build.py --compile-c` to generate port-comp.z64 within the roms folder

* Run `make test` to validate the persistent count save records and runtime tracking transitions

## What is this?

The Beta Quest mod is an entrance randomizer built from the NTSC 1.0 release.
It works like this:

Your file name is used to seed the random number generator, used to shuffle entrances. Every time you are spawned into the game, the mod intercepts your next entrance id, and compares it to a master entrance id table.

The bulk of all valid entrance ids are shuffled amongst themselves, meaning that if you touch an exit that takes you into an entrance index within this list, you will only ever end up at a spawn within this list.

A much smaller subset of valid entrance ids are randomly given an id by picking a random entrance id from the master table. Entrance Ids randomized this way are able to send you to a duplicate location. For example, entry points into the "generic" and Fairy Fountain grottos are randomized in this way.

An even smaller subset of valid entrance ids are not randomized to make it possible to obtain certain items.

## Which version should I use?
V3.0 uses a single ROM for all supported platforms.

Enable `PJ64 1.X FIX` in the file-select Options menu when using older emulators such as Project64 1.6. This applies a hack intended to eliminate the delay that occurs when pausing or getting game over. It causes a trippy graphical glitch, but is otherwise harmless. Leave the setting disabled, which is the default, on Wii VC and modern emulators.

## Gamplay Changes

 * Added a special mode where entrances are are constantly being shuffled. To play this mode, simply set your filename to "RNG-Only", case specific.

 * Added a special check to prevent wrong warps, as they cannot be safely randomized. Attempting to wrong warp will ruin your game. 

    Note: Cutscene skips should not be affected (Forest/Water/Shadow/Spirit medallions, warp songs, etc.)

 * Shortened several key quest cutscenes, and made it possible to press start to skip
    the final cutscene. A side effect of this is that you can no longer BA off of the
    Light Arrow cs.

 * Entrances that crash as a Child or Adult have been tweaked to not crash. As a result,
    all dungeons can be beaten as a child

 * The Nabooru Knuckle fight now also triggers as a child, preventing you from becoming
    trapped in the room.

 * Child Link is now able to equip all 3 tunics, and the Mirror Shield

 * Added a secret area that can only be reached by entering a grotto. It will disappear once you open the chest at the end.

    Note: Although the possibility is very small, beating the secret area may be mandatory for beating the game.

 * Until you obtain magic, Great Fairy Fountains will always take you to the magic one. The Magic Great Fairy Fountain's exit will depend on the initial entrance used

 * Ganon's Castle (outside area) spawns have been tweaked to keep you in bounds
 
 * All of Tower Collapse's temporary events (except for the collapse cutscene itself) have been made permanent

 * Farore's Wind restore points are retained when going through time 
 
 * The Song of Time door will now open when spawning from all entrances
 
 * Imported 1.2's Kakariko Graveyard to eliminate sticky graves
 
 * Holding L (Dpad-Up on Wii) and pressing different combinations of the following buttons when going through a loading zone will change your current tunic color:

     * Z, C-Up, C-Down, C-Left, C-Right
     * Start
     * R

V1A Changes:

* Imported 1.2's Ice Cavern to fix odd camera issue

* Patched classic OoT bug where dying outside Temple of Time would crash (thanks maxx)

* Modified the end of the Requiem cutscene so that it no longer sets the "dust storm" transition, which caused crashes/softlocks

* Modified Twinrova so that Phase 1 can be completed in 3 hits instead of 4

V2 Changes:

* Added D-pad boots

* Added Fast block push

* Added more cutscene skips

* Preset several save context flags

* Set fast text

* Set English text

* Add skulltula count text

V2.1 Changes:

* Added dungeon info and world map info menus (hold A on the inventory or map pause screens)

* Added fast chests

* Removed Navi proximity text boxes

* Fixed fog glitch

V2.2 Changes:

* Added Master Quest dungeon option (`./scripts/build.py --compile-c --mq`)

* Added bonko (Bonk One Hit KO) option (`./scripts/build.py --compile-c --bonko`)

* Added small key total to dungeon info menu

* Added fix for entering SoS grottos in Zora's Domain and Sacred Forest Meadow

* Added more quality of life improvements from Better OoT

V3.0 Changes:

* Restored Light Arrow cutscene BA

* Added Master Quest dungeons as a per-file option selected while entering a file name

* Added ROM-wide options to the file-select Options menu, shared across all files and disabled by default:

  * Bonko (Bonk One Hit KO)

  * Song cutscene speedups

  * PJ64 1.x pause and game-over delay fix

* Replaced the separate "Fix" and "No Fix" releases with a single ROM; use `PJ64 1.X FIX` in the file-select Options menu when running Project64 1.6 or other affected older emulators

* Item get messages report totals for:

  * Swords, shields, tunics, boots, songs, spiritual stones, and medallions

  * Boss Keys, compasses, maps, elemental arrows, Great Fairy spells, and occupied bottle slots

* Updated pause-menu totals to include:

  * Cleared dungeon bosses, defeated Ganondorf, and completed blue-warp dungeons

  * Freed carpenters

  * Cleared Ganon's Castle trial beams

  * Planted Magic Beans, triggered Ice Traps, collected Gold Rupees, and completed Silver Rupee rooms

  * Opened Mido's Green Rupee chest and the Haunted Wasteland Purple Rupee chest; the Areas menu shows these
    in a rightmost binary-status column on their corresponding regional rows

  * Defeated Iron Knuckles, White Wolfos, Lizalfos/Dinolfos, Gibdos, Morpha tentacles, Stalfos,
    Dead Hands, and Flare Dancers

* Expanded the inventory pause overlays:

  * Custom overlay panels omit menu titles and column headers, relying on fixed positions and row labels

  * All 255 goals from the pinned Beta Quest BingoSync generator are represented by stable IDs in `bingo.h`.
    `bingo.c` derives live current/target/completion state from inventory, scene flags, dungeon state, and the
    persistent encounter/objective tracker. Exact ammo, upgrade levels, current bottle/trade contents, Rupees,
    and unused keys remain reversible rather than being latched as completed. Bottle-content goals search the
    full inventory so glitched contents outside the four bottle slots still count.

  * Hold A for Dungeons, a fixed-column matrix of token/carpenter totals, current and collected Small Keys,
    Heart Pieces, Maps, Compasses, Boss Keys/Card, and rewards. Opened Boss Doors overlay Boss Keys, defeated
    bosses overlay rewards, normal rewards light from blue-warp completion, and Ganon's Light Medallion lights
    directly from ownership. Current Small Keys keep the ones digit fixed on the key and add a tens digit to
    its left when needed. Numeric count columns use the same width as icon columns and center their digits

  * Hold A + D-Up for Dungeon Events, organized into compact dungeon blocks for dungeon-specific kills,
    Spirit events, Ganon trials, and Sky Temple completion. Each objective uses a labeled row, with a tighter
    row pitch for Fire and Spirit's additional objectives. Jabu's three Tentacles and
    Fire's two Flare Dancers each use independently lit skulls. Dodongo's two Lizalfos
    fights have separate skulls. Gorons and Spirit's rusty switches use compact current/target progress.
    The Ganon row uses each trial's medallion for its dispelled beam and
    overlays a small door after reaching that trial's end.
    Boss Door state stays on the corresponding Boss Key in Dungeons

  * Hold A + D-Left for Counts, which groups Stalfos, Gibdos, Iron Knuckles, Dead Hands, White Wolfos, and
    Skull Kids beside icon-labeled Bean, Ice Trap, Gold/Silver Rupee, Cow, and soft-soil Skulltula totals

  * Hold A + D-Right for Areas, a count-only fixed matrix with regional token totals after skull icons,
    large `(child/adult)` token counts, and Heart Piece totals after Heart Piece icons. Icon and numeric
    count columns use matching widths, with digits centered in their columns

  * Hold A + D-Down for Gear, which uses compact icon grids for equipment, inventory, upgrades, capacities,
    and songs. The inventory includes exact bottle and trade contents; Stick, Nut, Bomb, Bow, Slingshot,
    Bombchu, and Bean icons overlay their current ammo in gray at zero, white below capacity, and green at
    capacity. Hearts, wallet-colored Rupees, and Skulltulas are stacked below equipment

  * Strength goals use exact decoded upgrade values: Bracelet 1, Silver 2, Gold 3, Black 4, Green 5, and Blue 6.
    The glitched colors come from the renderer reading beyond its two-entry Silver/Gold color table; value 7 is
    Bronze but is not a current Bingo goal.

  * Bullet Bag, Bomb Bag, and Quiver capacity goals require the exact named upgrade level. Gear tracks each
    capacity independently from its weapon and places Quiver, Bullet Bag, Bomb Bag, Stick, and Nut upgrades in
    a five-item row beneath Strength, Scale, Magic, Double Defense, and Stone of Agony. Capacity icons use OoT's
    green HUD digits; the smaller bag or quiver icon is used until the largest capacity is reached

  * Bottom of the Well, Ice Cavern, Gerudo Fortress, and Gerudo Training Ground retain their original
    no-completion-skull/no-reward-icon behavior

* Count-bearing message control codes now delegate through the Bingo metric API, keeping pickup-message and
  pause-menu totals consistent. Token pickup messages include the pending location flag that vanilla records
  after the message closes.

* MQ Ice Cavern White Wolfos counts recover from persistent room-clear flags when the actor's zero-health frame
  is not observed.

* Extended the existing fixed-size V3 count record through its reserved eight-byte tail. Existing V3
  records remain valid, while new binary objectives and unique Cow milk awards persist across saves.

* Dungeon Events uses exact persistent room-clear and switch flags for Big Octo, Dark Link, the four Poe
  sisters, the Spirit final platform, and the Spirit rusty switches. The rusty-switch indicator tracks both
  Vanilla switches or all four Master Quest switches.

* "Get to the End of" Ganon's Castle trial goals persist opening each trial's final door independently from
  the separate trial-beam dispel flags, with exact Vanilla and Master Quest switch mappings.

* Enemy defeat totals, including Skull Kids, update after each kill and roll back if a multi-enemy room is left
  uncleared

* Reworked the in-game entrance spoiler shown for file names beginning with `SL`:

  * Moved the spoiler menu to the world map pause screen

  * Added compact five-entry pages with shortened entrance names

  * Added source-sorted and destination-sorted views for visited entrances or the full spoiler

  * Added wraparound scrolling without empty pages

  * Tracks visited entrances, including generic and Fairy Fountain grottos

## TODO

* Audit the Master Quest Bingo goals to determine and implement how their requirements differ from Vanilla.

* Add a debug menu listing every Bingo goal and whether it is currently satisfied.
