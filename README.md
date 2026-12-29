# GC Core Dev

Shared systems, presentation and mod-pack behavior for Global Conflicts.
Core is not the full mod collection. It loads without GC Units, GC Missions,
GC Lobby, terrain packs, vehicle packs, or Realistic Combat Drones.

GC Core owns GC's customizations of third-party addon behavior and UI, including
CSI and ACE. GC Lobby owns its game-mode phases, role claims and spectator
bodies. When a customization needs Lobby state, Core reads that state when
Lobby is present and implements the third-party behavior here.

## GC Saline Bolus

A medic can give saline to either arm and speed up the infusion when a
casualty needs fluid quickly. Look directly at the attached bag and hold
**F** on **Apply pressure to bag**. Release F to resume the normal drip.
The bag keeps its progress, so a medic can stop to give another treatment
and resume with only the remaining fluid to deliver.

With the tested ACE Medical Dev settings, a fresh bag delivers **750 mL**.

Full-bag pressure time increased from **15 to 25 seconds** on both arms.

| Method | Flow rate | Time for a full bag |
| --- | ---: | ---: |
| Normal drip | 8.33 mL/s | 90 seconds |
| Continuous pressure | 30 mL/s | 25 seconds |

Pressure delivers saline at 3.6 times the normal rate. For example, four
seconds of pressure delivers about 120 mL. Six seconds of normal drip adds
50 mL. The remaining 580 mL takes about 19.3 more seconds of pressure.

The server advances the existing saline treatment and caps delivery at
one bag. ACE still controls the dose and the patient's blood pressure
response. Airway, oxygen and chest treatments are unchanged. With ACE
medical litter enabled, the empty bag drops from the treated arm.

Core uses its existing ACE All in One Dev dependency. Leave standalone
GC Saline Bolus disabled when running this build to avoid duplicate scripts.

## Optional GC Suppression integration

With GC Suppression builds that define `GC_SUPPRESSION_ENABLE_API`, Core
restricts suppression in GC Lobby to a living player controlling a playable
character during GAME. Core checks the current phase and possession when
suppression runs. It never changes the client's explicit `SetEnabled` choice.
Outside GC Lobby the original switch applies, with spectator exclusion for
Playable Selector when present. Older Suppression builds retain their own behavior.

## Direct requirements

Alongside Arma Reforger, Core requires:

- **ACE All in One Dev** (`65AD7BE594439A52`), the official collection of ACE Dev
  modules. It includes ACE Core Dev and ACE Medical Core Dev
  (`6586079789278413`), along with pointing, captives, overheating and the other
  ACE systems.
- **ACE Wirecutters Dev** (`6A6B47EE931B1A21`) and **ACE Medical AI Dev**
  (`6A1AF6DD9938A580`) supplement All in One Dev 1.5.44.
- **CSI**, for GC's HUD customizations, including the compass, squad roster and radar.

Equipment, weapon, mortar, vehicle and unit overrides now belong to GC Units.
Worlds, mission headers and terrain-specific data belong to GC Missions.
Moved resources retain their GUIDs, so saved references continue to identify them
when the owning addon is loaded. Update all three Dev checkouts together.

Use GC Workshop to load/download the full collection. Workshop dependencies are
updated through the game's native dependency actions; Core runs no updater.
This branch uses the Dev identity `623555110E2B2CA1`; published release packages
are separate and are not changed by editing this checkout.
