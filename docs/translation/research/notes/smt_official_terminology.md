# Atlus official English terminology for Megami Tensei / Shin Megami Tensei (baseline for 偽典・女神転生 東京黙示録)

Research date: 2026-11-23. Scope: names and terms only.

**How to read these notes**

- **OFFICIAL** = a string used in an Atlus/Atlus West (Sega of America) English release; the game is named.
- **FAN** = a wiki or fan-tool convention for a game that never had an official English release (SMT II, SMT if..., SMT NINE, Devil Summoner 1, Kyuuyaku, Majin Tensei, Giten).
- **INFERENCE** / **RECOLLECTION** = my own reasoning or memory; not confirmed by a fetched source. Treat as a to-verify item.
- Kana readings in the tables are researcher-supplied standard readings (the cited sources give kanji only) unless a romaji is quoted from a source.

**Access limits that shape confidence.** The two main fan wikis could not be opened directly: megatenwiki.com sits behind a bot check (HTTP 403) and megamitensei.fandom.com returned HTTP 402. Their content is cited only where a search-engine summary of the page reported it; those rows are marked "(snippet)". The main machine-readable source is the open data of the *Megami Tensei Fusion Tools* project (aqiu384), which stores per-game English names and a Japanese-to-English name compendium. Abbreviation used below:

| Key | What it is | URL |
|---|---|---|
| FT-RACE | Fusion Tools compendium, English race name -> Japanese | https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/race-names.json |
| FT-DEMON | Fusion Tools compendium, 778 English demon names -> Japanese | https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/demon-names.json |
| FT-SKILL | Fusion Tools compendium, 2,080 English skill names -> Japanese | https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/skill-names.json |
| FT-ELEM | Fusion Tools compendium, element/ailment/stat labels | https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/elem-names.json |
| FT-SMT1 | Fusion Tools SMT I data (race list, Japanese->English skills, demons, item drops) | https://github.com/aqiu384/megaten-fusion-tool/tree/master/src/app/smt1/data |
| FT-SH | Fusion Tools Soul Hackers data (race list, skill list with effect text) | https://github.com/aqiu384/megaten-fusion-tool/tree/master/src/app/dssh/data |
| FT-game | Per-game `comp-config.json` / `demon-data.json` / `skill-data.json` (smt3, smtsj, smt4, smt4f, smt5, sh2, desu1, desu2, p1, krch, krao, rrch, smt2, smtif, smt9, dsum, kmt1, mjn1, mjn2) | https://github.com/aqiu384/megaten-fusion-tool/tree/master/src/app |

Game codes used in "used by" columns: **SMT1** = Shin Megami Tensei (iOS English, 2014); **NOC** = SMT III Nocturne (tool data follows the HD Remaster naming); **SJ** = Strange Journey / Redux; **SMT4** / **SMT4A** = SMT IV / IV Apocalypse; **SMT5** = SMT V / Vengeance; **SH** = Devil Summoner: Soul Hackers (3DS English, 2013); **SH2** = Soul Hackers 2; **RK-PS2** = Raidou Kuzunoha 1 and 2 (PS2); **RK-R** = Raidou Remastered (2025); **P1** = Persona (tool data; PSP-era naming); **P5** = Persona 5 Royal; **DS1/DS2** = Devil Survivor 1/2. Fan-only datasets: smt2, smtif, smt9, dsum, kmt1, mjn1, mjn2.

## 1. Races / clans (種族): Japanese list with official English equivalents

### Takeaway
Nearly every classic race has a stable official English label that has not changed since Nocturne (2004); the real disagreements are few: 大天使 (Seraph in Nocturne and the SMT I data, Herald everywhere since 2009-2010), 幽鬼 (Haunt, but Ghost in SMT IV and Devil Survivor 2), and a handful of rare races. Three pairs in the brief need correcting: 秘神 is Enigma only (Zealot is 狂神), 英雄 is Hero (Famed is 英傑), and 天魔 is Tenma (never Deity).

### Cited Findings

**Table 1A. Core classic races.** Japanese<->English pairing is from FT-RACE; "used by" is read from each game's race list in FT-game. Confidence: high for pairs present in FT-RACE and in at least one officially localised game's list; medium where noted.

| Japanese | Reading | Official English (preferred) | Used by (official games) | Variants / notes |
|---|---|---|---|---|
| 大天使 | だいてんし | **Herald** | SJ, SMT4, SMT4A, SMT5, SH, SH2 | **Seraph** in NOC (2004 and HD) and in the SMT1 race list. Literal: "Archangel". |
| 女神 | めがみ | Megami | all | none |
| 魔神 | まじん | Deity | all | none |
| 天使 | てんし | Divine | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2, DS, P1 | none |
| 堕天使 | だてんし | Fallen | same set | none |
| 霊鳥 | れいちょう | Avian | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2, DS | none |
| 妖鳥 | ようちょう | Flight | SMT1, P1, SJ, SMT4, SMT4A, SH | absent from NOC, SMT5, SH2 |
| 凶鳥 | きょうちょう | Raptor | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2, P1 | none |
| 鬼女 | きじょ | Femme | all mainline, SH, DS, P1 | none |
| 夜魔 | やま | Night | all mainline, SH, SH2, P1 | none |
| 妖精 | ようせい | Fairy | all | none |
| 魔王 | まおう | Tyrant | all mainline, SH, SH2, DS | none |
| 邪神 | じゃしん | Vile | all | none |
| 妖魔 | ようま | Yoma | all mainline, SH, SH2, P1 | none |
| 地霊 | じれい | Jirae | all mainline, SH, SH2, P1 | none |
| 魔獣 | まじゅう | Beast | all | none |
| 妖獣 | ようじゅう | Wilder | all mainline, SH, SH2, DS, P1 | none |
| 聖獣 | せいじゅう | Holy | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2 | none |
| 神獣 | しんじゅう | Avatar | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2, DS | none |
| 龍神 | りゅうじん | Dragon | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2, DS | none |
| 龍王 | りゅうおう | Snake | same + P1 | none |
| 邪龍 | じゃりゅう | Drake | SMT1, P1, SJ, SMT4, SMT5, SH, SH2 | not a race in NOC |
| 鬼神 | きしん | Kishin | SMT1, NOC, SJ, SMT4, SMT5, SH, SH2, DS | none |
| 破壊神 | はかいしん | Fury | NOC, SJ, SMT4, SMT5, SH, SH2 | none |
| 地母神 | ちぼしん | Lady | NOC, SJ, SMT4, SMT5, SH, SH2 | none |
| 邪鬼 | じゃき | Jaki | SMT1, P1, DS, SJ, SMT4, SMT5, SH, SH2 | none |
| 妖鬼 | ようき | Brute | SMT1, NOC, SJ, SMT4, SMT5, SH, P1 | none |
| 幽鬼 | ゆうき | **Haunt** | SMT1, NOC, P1, SJ, SH, SMT5 | **Ghost** in SMT4, SMT4A, DS2 (FT-RACE lists both Haunt and Ghost against 幽鬼) |
| 悪霊 | あくりょう | Spirit | SMT1, P1, SJ, SMT4, SMT4A, SH | none found ("Specter" not found in any dataset) |
| 屍鬼 | しき | Undead | SMT1, SMT4, SMT4A, SH | "Ghoul" not found as a race label in any dataset |
| 外道 | げどう | Foul | SMT1, NOC, SJ, SMT4, SMT5, SH, P1 | none |
| 精霊 | せいれい | Element | SMT1, NOC, SMT4, SMT5, SH, SH2, DS, RK | SJ does not list Element (its list has "Prime"; pairing not confirmed) |
| 御魂 | みたま | Mitama | NOC, SJ, SMT4, SH, SH2, DS, RK-R | none |
| 幻魔 | げんま | Genma | NOC, SJ, SMT4, SMT5, SH, SH2, DS | none |
| 魔人 | まじん | Fiend | NOC, SJ, SMT4, SMT5, DS2, P1 | wiki literal gloss "Demonic Person" (megatenwiki SMT V translation table, snippet) |
| 国津神 | くにつかみ | Kunitsu | SMT4, SMT4A, SMT5 | none |
| 天津神 | あまつかみ | Amatsu | SMT4, SMT4A | none |
| 威霊 | いれい | Entity | NOC, SMT4, SMT4A, SH | none in FT-RACE |
| 秘神 | ひしん | Enigma | SJ, SMT4, SMT4A, SMT5, SH | not Zealot |
| 狂神 | きょうしん | Zealot | SJ, SMT4, SMT4A, SH | none |
| 死神 | しにがみ | Reaper | SJ, SMT4, SMT4A, SH, SH2 | in Persona the same kanji is the Death arcana |
| 神霊 | しんれい | Godly | SMT4 | none |
| 英雄 | えいゆう | Hero | SH, SH2, DS2 | not Famed |
| 英傑 | えいけつ | Famed | SMT4, SMT4A | none |
| 軍神 | ぐんしん | Wargod | NOC, SMT5 | none |
| 妖樹 | ようじゅ | Wood | SJ, SMT4, SMT4A, SH | none |
| 神樹 | しんじゅ | Tree | SJ, SMT4, SMT4A, SH | none |
| 怪異 | かいい | Rumor | SH, SH2 | none |
| 珍獣 | ちんじゅう | UMA | SJ, SH, SMT5 | SMT4/4A use a separate race フード = Food |
| 天女 | てんにょ | Nymph | SJ, SMT4, SMT4A | none |
| 超人 | ちょうじん | Meta | P1, SJ (boss class) | medium confidence; wiki literal gloss "Superhuman" (megatenwiki SMT V table, snippet) |
| 人間 | にんげん | Human | SJ, SMT4, SMT5 | none |
| 混沌王 | こんとんおう | Chaos (SMT4) / King (SMT5) | SMT4, SMT5 | same kanji, two labels |
| 軍勢 | ぐんぜい | Horde | SMT4, SMT4A | none |

- Source for the Japanese<->English pairs above — [FT-RACE](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/race-names.json); per-game lists — [FT-game folder](https://github.com/aqiu384/megaten-fusion-tool/tree/master/src/app) (`smt1`, `smt3`, `smtsj`, `smt4`, `smt4f`, `smt5`, `dssh`, `sh2`, `desu1`, `desu2`, `p1` `comp-config.json`).

**Table 1B. Races that exist in the 1990s games but are not in FT-RACE.** Confidence: medium-low; English labels come from the SMT1/SMT2 race lists of the tool, Japanese from a Japanese fan table for SMT II and from wiki snippets.

| Japanese | Reading | English label found | Status | Source / notes |
|---|---|---|---|---|
| 天魔 | てんま | Tenma | OFFICIAL-likely (SMT1 race list); also FAN for Majin Tensei II | SMT1 Tenma members: Agni, Indrajit, Mahakala, Ravana, Seiten Taisei, Shiva, Yama. Not used by any later official game. [FT-SMT1](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/comp-config.json) |
| 闘鬼 | とうき | Touki | OFFICIAL in DS1/DS2 race lists; SMT1 race list | SMT1 Touki members: Gozuki, Mezuki, Nezha, Spartoi, Yaksha, Yaksini. [FT-SMT1](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/demon-data.json), [FT desu1](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/desu1/data/comp-config.json) |
| 獣人 | じゅうじん | Therian | SMT1 race list; megatenwiki Race page pairs Therian with 獣人 (snippet) | Members: Werecat, Weredog, Werewolf. [megatenwiki Race](https://megatenwiki.com/wiki/Race) |
| メシア教徒 (SMT II: メシアン) | — | Messian | SMT1 race list; megatenwiki/fandom pair Messian with メシア教徒 (snippet) | [fandom Race and species](https://megamitensei.fandom.com/wiki/Race_and_species); Japanese SMT II label メシアン from [SMT II 大種族表](https://www.ne.jp/asahi/gaola/eastasia/game/dds/2_shuzoku.html) |
| ガイア教徒 (SMT II: ガイアーズ) | — | Gaean | same | same sources |
| マシン | — | Machine | SMT1 race list (and FAN for SMT II) | FT-RACE separately maps "Cyber" to 機械 (SMT4, SH2). |
| デモノイド | — | Demonoid | FAN (SMT II never localised) | Japanese from the SMT II table; English from the tool's SMT II list. |
| ワクチン / ウイルス | — | Vaccine / Virus | FAN (SMT II) | same |
| 神将 | しんしょう | none found | Japanese only | Listed as an L-N race of the 鬼神族 group in the SMT II table. |
| 造魔 | ぞうま | Zoma | SH race list (Japanese is my recollection) | [FT-SH](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/comp-config.json) |
| 祖神 | そしん | Soshin | FAN (Majin Tensei II) | [FT mjn2](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/mjn2/data/comp-config.json) |
| 怪獣 | かいじゅう | Kaiju | FAN (Kyuuyaku Megami Tensei) | [FT kmt1](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/kmt1/data/comp-config.json) |

- The Japanese SMT II table gives the full 1994 race set with alignment cells: 神霊, 天津神, 魔神, 女神 (L-L/L-N); 神将, 破壊神, 地母神, 国津神; 大天使; 龍神; 霊鳥; 神獣, 聖獣; 精霊; 妖魔, 夜魔, 妖精; 天使, 堕天使; 龍王; 妖鳥; 魔獣; 地霊, 妖鬼, 鬼女; デモノイド; メシアン, ガイアーズ; 邪神; 魔王; 邪龍; 凶鳥; 妖獣; 邪鬼; 屍鬼, 幽鬼, 悪霊; 外道; マシン, ワクチン, ウイルス; 妖樹 — [真・女神転生2 大種族表](https://www.ne.jp/asahi/gaola/eastasia/game/dds/2_shuzoku.html)
- The same table gives the Japanese **大種族** (race-group) names: 神族, 鬼神族, 魔族, 飛天, 龍族, 鳥族, 獣族, 鬼族, 精霊, 邪霊, 外道, マシン, 樹霊, 人. So 邪霊 is the *group* containing 屍鬼/幽鬼/悪霊, not a single race, in SMT II — [真・女神転生2 大種族表](https://www.ne.jp/asahi/gaola/eastasia/game/dds/2_shuzoku.html)
- The fusion tool's English group labels (DEITIES, ICONS, NETHERS, AERIALS, DRAGONS, AVIANS, BEASTS, BRUTES, ELEMENTS, SPIRITS, FOULS, HUMANS, MACHINES, VEGETATION) are tool/wiki conventions (FAN), not Atlus strings; megatenwiki calls the group level "Species" — [FT-SMT1 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/comp-config.json); [megatenwiki Species](https://megatenwiki.com/wiki/Species)
- Full SMT1 English race list in the tool: Deity, Megami, Tenma, Kishin, Femme, Vile, Tyrant, Yoma, Night, Fairy, Seraph, Divine, Fallen, Dragon, Snake, Drake, Avian, Flight, Raptor, Avatar, Holy, Beast, Wilder, Touki, Brute, Jirae, Jaki, Element, Haunt, Spirit, Undead, Foul, Therian, Messian, Gaean, Fiend, Machine — [FT-SMT1 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/comp-config.json)
- Full Soul Hackers (3DS) English race list: Deity, Megami, Enigma, Entity, Fury, Lady, Kishin, Vile, Reaper, Zealot, Genma, Yoma, Fairy, Night, Tyrant, Herald, Divine, Fallen, Dragon, Snake, Drake, Avian, Flight, Raptor, Avatar, Holy, Beast, UMA, Wilder, Jirae, Brute, Femme, Jaki, Element, Mitama, Haunt, Spirit, Undead, Tree, Wood, Foul, Rumor, Hero, General, Ranger, Zoma — [FT-SH comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/comp-config.json)
- Nocturne English race list: Deity, Megami, Fury, Lady, Kishin, Holy, Yoma, Fairy, Divine, Fallen, Snake, Beast, Jirae, Brute, Femme, Vile, Tyrant, Night, Wilder, Haunt, Foul, Seraph, Wargod, Genma, Dragon, Avatar, Avian, Raptor, Entity, Fiend, Element, Mitama — [FT smt3 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt3/data/comp-config.json)
- SMT V / Vengeance English race list: Herald, Megami, Avian, Divine, Yoma, Vile, Raptor, Deity, Wargod, Avatar, Holy, Genma, Element, Fairy, Beast, Jirae, Fiend, Jaki, Wilder, Fury, Lady, Dragon, Kishin, Kunitsu, Femme, Brute, Fallen, Night, Snake, Tyrant, Drake, Haunt, Foul, Enigma, UMA, Qadistu (女魔), Devil (悪魔), Primal (原天使), Proto (神造魔人), Panagia (至聖女), King (混沌王), Human — [FT smt5 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt5/data/comp-config.json); Japanese for the new ones from [FT-RACE](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/race-names.json)
- Raidou games (PS2 and the 2025 remaster) do not use the classic races; they use seven "orders": Pyro, Frost, Volt, Wind, Fury, Pagan, Skill (plus Element/Mitama, and Spirit/Fiend/Evil in Raidou 2) — [FT rrch comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/rrch/data/comp-config.json); [FT krao comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/krao/data/comp-config.json)
- Persona (tool data) uses, for its demon races: Night, Yoma, Fairy, Divine, Fallen, Snake, Drake, Flight, Raptor, Beast, Wilder, Femme, Brute, Jirae, Jaki, Haunt, Spirit, Grave, Foul, Karma, Fiend, Meta — [FT p1 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/p1/data/comp-config.json)
- Translation history: the 大天使 race "was originally localized as 'Seraph' in Nocturne" and was renamed when Strange Journey added a demon actually called Seraph to that race; English race names are reported to have a hard six-character limit — [Giant Bomb, "Demon" concept page](https://www.giantbomb.com/demon/3015-7650/) (also reported from the [megatenwiki Race page](https://megatenwiki.com/wiki/Race), snippet). Note the SMT1 list contains seven-letter labels (Element, Therian, Messian, Machine), so the limit is not universal.
- For the Nocturne HD Remaster the Sega of America team "considered relocalizing certain demon races" but shelved it because changing an earlier game would conflict with later entries (Josh Malone, lead editor) — [VICE, 28 May 2021](https://www.vice.com/en/article/what-its-like-updating-a-classic-like-shin-megami-tensei-nocturne-for-2021/). This is why Nocturne HD still says Seraph.
- megatenwiki keeps per-game "Translations in ..." pages (Japanese name, official English, literal gloss), including a "Races" table for SMT V: Vengeance where 大天使 is glossed "Archangel", 超人 "Superhuman", 魔人 "Demonic Person" (literal glosses, not the official labels) — [megatenwiki, Translations in SMT V: Vengeance](https://megatenwiki.com/wiki/Translations_in_Shin_Megami_Tensei_V:_Vengeance) (snippet)

### Inferences
- For a 1990s-system game, the safest baseline is the Strange Journey / SMT IV / Soul Hackers 3DS / SMT V consensus (Table 1A "preferred" column), which differs from the SMT1 list in only one common race (Herald vs Seraph). "Prefer the most recent/most consistent form" selects **Herald** for 大天使 and **Haunt** for 幽鬼 (SMT V returned to Haunt after SMT IV's Ghost).
- The tool's SMT1 dataset is presumed to follow the 2014 iOS English text (SMT I has no other official English, the dataset dates from 2018, its item names show tight length-limited abbreviations, and megatenwiki pairs the same labels Therian/Messian/Gaean with the Japanese). This is an inference; the tool does not state its source. Treat "SMT1 uses Seraph/Tenma/Touki" as medium confidence until checked against the iOS game itself.
- 天魔, 闘鬼, 獣人, メシア教徒, ガイア教徒 and マシン have no post-2014 official label, so the SMT1 forms (Tenma, Touki, Therian, Messian, Gaean, Machine) are the only official-lineage candidates.
- FT-RACE writes Vermin as 幽虫; my recollection is that Strange Journey / SMT IV print 妖虫. Verify before relying on either (RECOLLECTION).
- RECOLLECTION, unverified: Strange Journey labels 精霊 "Prime" and 威霊 "Geist"; Raidou's Japanese order names are 紅蓮属/銀氷属/雷電属/疾風属/蛮力属/外法属/技芸属.

### Gaps
- No official English found for 怪人, 狂人, 邪霊 (as a single race), 神将, or the SMT1-list "Fiend" (its Japanese counterpart in SMT I could not be identified; the tool lists no demons under it).
- The Japanese for Soul Hackers "General" and "Ranger", and for Persona "Grave" and "Karma", was not captured.
- DemiKids / Devil Children race names: megatenwiki has a "Translations in Devil Children Light Book and Dark Book" page but it could not be opened; no data collected.
- Direct page text of megatenwiki "Race" and fandom "Race and species" (per-game tables with romaji) could not be read; a human should open them to confirm Table 1B and the readings.
- No Atlus USA interview was found in which a localiser explains the race-name scheme itself (the Seraph->Herald reason and the six-character limit come from fan/encyclopedia pages, not staff quotes).

## 2. Alignment terms

### Takeaway
The two axes are written Law / Neutral / Chaos and Light / Neutral / Dark in English, matching the Japanese LAW/NEUTRAL/CHAOS and LIGHT/NEUTRAL/DARK; faction naming is where official sources drift (Gaea vs Gaia; Ring vs Cult), and I could not confirm the exact SMT I iOS wording.

### Cited Findings
- Japanese sources present alignment as a 3x3 grid LIGHT/NEUTRAL/DARK by LAW/NEUTRAL/CHAOS, abbreviated L-L, L-N, L-C, N-L, N-N, N-C, D-L, D-N, D-C — [真・女神転生2 大種族表](https://www.ne.jp/asahi/gaola/eastasia/game/dds/2_shuzoku.html)
- The fusion tool stores the same two-axis alignment per race for SMT1 (e.g. Deity = Light-Law, Kishin = Light-Chaos, Fairy = Neutral-Neutral, Jaki = Dark-Law, Tyrant = Dark-Chaos, Messian = Neutral-Law, Gaean = Neutral-Chaos) — [FT-SMT1 alignments.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/alignments.json)
- Soul Hackers 3DS skill text (as paraphrased by the tool) refers to "Law allied demons" and "Neutral demons" and to "extremely opposite aligned units" — [FT-SH skill-data.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/skill-data.json)
- ガイア教団 is titled **Ring of Gaea** on megatenwiki, with affiliation Chaos; its members are ガイア教徒 (ガイアキョウト in the Super Famicom/PC Engine text), ガイアーズ in SMT II, ガイア in 20XX; English member term "Gaean", doctrine "Gaeanism" — [megatenwiki, Ring of Gaea](https://megatenwiki.com/wiki/Ring_of_Gaea) (snippet)
- The Nocturne English localisation calls the group the **Cult of Gaea** — [megatenwiki, Characters in SMT III: Nocturne](https://megatenwiki.com/wiki/Characters_in_Shin_Megami_Tensei_III:_Nocturne) (snippet)
- The fandom wiki glosses the races as "Gaean (ガイアーズ, Gaiazu, Cult of Gaea)" and "Messian (メシア教徒, Meshia Kyouto, Order of Messiah)" and describes the Order of Messiah as the Law-side rival — [fandom, Race and species](https://megamitensei.fandom.com/wiki/Race_and_species) (snippet)
- "Cult of Gaia" and "Order of Messiah" were fandom-wiki page names (a wiki forum thread discusses them), i.e. wiki conventions rather than demonstrated in-game strings — [fandom forum thread](https://megamitensei.fandom.com/wiki/Forum:Cult_of_Gaia_and_Order_of_Messiah_pages.) (snippet)
- megatenwiki's Messian page lists "Messian Faith" as an English rendering tied to Shin Megami Tensei (メシア教), but the page is a stub — [megatenwiki, Messian](https://megatenwiki.com/wiki/Messian) (snippet)
- English Wikipedia's SMT I article describes the choice as siding with "the Messians" or "the Ring of Gaia" — [Wikipedia, Shin Megami Tensei (video game)](https://en.wikipedia.org/wiki/Shin_Megami_Tensei_(video_game)) (snippet; encyclopedia wording, not a game string)

| Japanese | Official / attested English | Status |
|---|---|---|
| ロウ / LAW | Law | OFFICIAL (all localised games; attested in SH text above) |
| ニュートラル / NEUTRAL | Neutral | OFFICIAL |
| カオス / CHAOS | Chaos | OFFICIAL |
| LIGHT / DARK (ライト/ダーク) | Light / Dark | OFFICIAL-lineage (tool fusion charts are labelled "Light and Neutral Normal Fusions" / "Dark Normal Fusions") — [FT translations.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/translations.json) |
| メシア教徒 / メシアン | Messian(s) | SMT1 race list; wiki-standard |
| ガイア教徒 / ガイアーズ | Gaean(s) | SMT1 race list; wiki-standard |
| ガイア教団 | Ring of Gaea (megatenwiki title) / Cult of Gaea (Nocturne) | two official-lineage forms |
| メシア教 / メシア教団 | Messian Faith / Order of Messiah (wiki forms) | not confirmed against a game script |

### Inferences
- "Gaea" (with e) is the spelling in every form attributed to an official localisation (Nocturne "Cult of Gaea", "Ring of Gaea", "Gaean"); "Gaia" appears in wiki-coined names and in Wikipedia prose. A baseline of **Messians / Gaeans / Ring of Gaea** is the most defensible, with the church itself the weakest link.
- "Law-aligned" style compounds ("Law-aligned", "Chaos-aligned", "Light-Law") are normal English usage on the wikis; I found no source showing how a game UI hyphenates the two-axis label.

### Gaps
- I could not confirm the SMT I iOS in-game wording for メシア教 / ガイア教 (e.g. whether the script says "Gaeans" or "Gaians", "Messian Church" or "Order of Messiah"); the iOS script is not quoted in any source I could open.
- I could not confirm from a primary source that "Ring of Gaea" is the SMT IV in-game string (megatenwiki's title policy suggests it is, but the page could not be opened).
- No source found for an official English of メシア教会 / カテドラル-era church titles.

## 3. Classic skill and spell names

### Takeaway
The katakana spell names have one fixed Atlus romanisation each, shared by every localised game (Agi/Agilao/Agidyne, Maragi/Maragion, Bufu/Bufula, Zio/Zionga, Zan/Zanma, Megido/Megidola/Megidolaon, Dia/Diarama/Diarahan, -kaja/-nda, etc.); the disagreements are confined to translated attack names (e.g. 毒ガスブレス = Venom Breath / Poison Breath / Toxic Cloud) and a few edge cases (ハンマ, マカジャマ, サバトマ).

### Cited Findings

Method: Japanese->English pairs come from the tool's SMT1 Japanese skill file and the 2,080-entry compendium; "used by" lists the officially localised datasets whose skill list contains that exact English name (SMT1, SH, SJ, RK-PS2, P1). Nocturne, SMT IV, SMT V and Raidou Remastered store skills by ID in the tool, so they were only spot-checked: all four contain Agi / Agidyne / Maragi, and Nocturne/SMT IV/SMT V contain Agilao. Sources for all tables in this section: [FT-SMT1 jap-skills.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/jap-skills.json), [FT-SKILL](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/skill-names.json), [FT-SH skill-data.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/skill-data.json), [FT smtsj](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smtsj/data/skill-data.json), [FT smt3](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt3/data/skill-data.json), [FT rrch](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/rrch/data/skill-data.json). Confidence: high for the transliterated spells; medium for translated attack names (the tool's SMT1 provenance is inferred, see section 1).

**Table 3A. Attack, healing and support spells (transliterated; no known variants unless noted)**

| Japanese | Official English | Used by |
|---|---|---|
| アギ / アギラオ / アギダイン | Agi / Agilao / Agidyne | Agi, Agilao: SMT1, SH, SJ, P1 (+NOC, SMT4, SMT5); Agidyne: SJ, RK-PS2, P1 (+NOC, SMT4, SMT5, RK-R) |
| マハラギ / マハラギオン / マハラギダイン | Maragi / Maragion / Maragidyne | SMT1, SH, SJ, RK-PS2, P1 (-dyne: SJ, RK-PS2, P1) |
| ブフ / ブフーラ / ブフダイン | Bufu / Bufula / Bufudyne | same pattern |
| マハブフ (マハーブフ) / マハブフーラ / マハブフダイン | Mabufu / Mabufula / Mabufudyne | same pattern; SMT I spells it マハーブフ |
| ジオ / ジオンガ / ジオダイン | Zio / Zionga / Ziodyne | same pattern |
| マハジオ / マハジオンガ / マハジオダイン | Mazio / Mazionga / Maziodyne | same pattern |
| ザン / ザンマ / ザンダイン | Zan / Zanma / Zandyne | SMT1, SH, RK-PS2, P1 (the Zan family is not in the SJ skill list) |
| マハザン / マハザンマ / マハザンダイン | Mazan / Mazanma / Mazandyne | SMT1, SH, RK-PS2, P1 |
| メギド / メギドラ / メギドラオン | Megido / Megidola / Megidolaon | Megido, Megidolaon: SMT1, SH, SJ, P1; Megidola: SH, SJ, P1 |
| ディア / ディアラマ / ディアラハン | Dia / Diarama / Diarahan | SMT1, SH, SJ, RK-PS2, P1 |
| メディア / メディラマ (メディアラマ) / メディアラハン | Media / Mediarama / Mediarahan | Media, Mediarahan: SMT1, SH, SJ, P1; Mediarama: SH, SJ, P1 |
| パトラ | Patra | SMT1, SH, SJ, RK-PS2, P1 |
| ペンパトラ | Penpatra | SMT1 only (later games use メパトラ = **Me Patra**: SH, SJ) |
| ポズムディ / パララディ / ペトラディ | Posumudi / Paraladi / Petradi | SMT1, SH, SJ, P1 |
| チャームディ | Charmdi | SH (English present in SH list; Japanese pairing inferred) |
| クロズディ | Mutudi | SJ |
| リカーム / サマリカーム / リカームドラ | Recarm / Samarecarm / Recarmdra | SMT1, SH, SJ, P1 |
| ハマ / ハマオン | Hama / Hamaon | Hama: SH, SJ, P1; Hamaon: SH, SJ, P1 |
| ハンマ | **Hama** (SMT1) vs **Hanma** (SH) | SMT I has only ハンマ/マハンマ and the SMT1 data renders ハンマ as Hama; Soul Hackers has ハマ, ハンマ and ハマオン side by side and renders ハンマ as Hanma |
| マハンマ / マハンマオン | Mahama / Mahamaon | Mahama: SMT1, SJ, P1; Mahamaon: SJ |
| ムド / ムドオン | Mudo / Mudoon | SMT1, SH, SJ, P1 |
| マハムド / マハムドオン | Mamudo / Mamudoon | SJ, RK-PS2, P1 |
| ムドラ | Mudola | SH |
| タルカジャ / ラクカジャ / スクカジャ / マカカジャ | Tarukaja / Rakukaja / Sukukaja / Makakaja | SMT1, SH, SJ (not Makakaja), P1 |
| タルンダ / ラクンダ / スクンダ | Tarunda / Rakunda / Sukunda | SMT1, SH, SJ, P1 |
| デカジャ / デクンダ | Dekaja / Dekunda | SH, SJ, P1 |
| テトラカーン / マカラカーン | Tetrakarn / Makarakarn | SMT1, SH, SJ, P1 |
| テトラジャ | Tetraja | SMT1, SH, SJ, P1 |
| ドルミナー | Dormina | SMT1, SH, SJ, RK-PS2, P1 |
| プリンパ | Pulinpa | SMT1, RK-PS2, P1 |
| シバブー | Shibaboo | SMT1, SJ, P1 |
| マリンカリン | Marin Karin | SMT1, SH, SJ, RK-PS2, P1 |
| ハピルマ | Hapirma | SMT1, P1 |
| マカジャマ | **Makajam** (SMT1, RK-PS2, P1) vs **Makajama** (SJ) | two official forms |
| テンタラフー | Tentarafoo | SMT1 |
| マカトラ / マカトランダ | Makatora / Makatranda | SMT1 |
| トラエスト | Traesto | SMT1, P1 |
| トラポート | Traport | SMT1 |
| トラフーリ | Trafuri | SMT1 |
| マッパー | Mapper | SMT1, SH |
| エストマ | Estoma | SMT1, SH, P1 |
| リフトマ | Liftoma | SH, P1 |
| リベラマ | Riberama | SH |
| ネクロマ | Necroma | SH |
| サバトマ | **Sabatoma** (SMT1, SH) vs **Sabbatma** (SJ) | two official forms |
| リムドーラ | Rimdora | SMT1 |
| ライトマ | Lightoma | in the compendium, but no localised dataset I checked contains it |
| ポイズマ | Poisma | SJ, P1 |
| ペトラ | Petra | RK-PS2 |

**Table 3B. Translated attack and ability names (variants exist)**

| Japanese | English and where used | Notes |
|---|---|---|
| ファイアブレス | Fire Breath — SMT1, SH, SJ, RK-PS2, P1 | stable |
| アイスブレス | Ice Breath — SMT1, SH, SJ, P1 | stable |
| 毒ガスブレス | **Venom Breath** (SMT1) / **Poison Breath** (SH, P1) / **Toxic Cloud** (SJ) | three official forms |
| フォッグブレス | Fog Breath — SMT1, SJ, P1 | stable |
| 絶対零度 | Glacial Blast — SJ, RK-PS2 | "Absolute Zero" not found in any dataset |
| 吸血 | Life Drain — SJ | |
| 吸魔 | Mana Drain — SJ (compendium also lists "Spirit Drain", game not identified) | |
| エナジードレイン | Energy Drain — SJ | |
| 麻痺噛みつき | Stun Bite — SMT1, P1 | |
| 毒かみつき / 毒噛みつき | Venom Bite — SMT1, P1 | |
| 石化噛みつき | Stone Bite — SMT1, SH, P1 | |
| 魅惑噛みつき | Charm Bite — SMT1 | |
| 麻痺引っかき | Stun Claw — SMT1, SJ, P1 | |
| 毒引っかき | **Venom Claw** (SMT1) / **Poison Claw** (SJ, P1) | |
| 毒針 / 麻痺針 | Toxic Sting (SMT1, SJ, P1) / Stun Needle (SMT1, P1) | |
| 噛みつき (かみつき) | Feral Bite — SMT1, SH, P1 | |
| 引っかき (ひっかき) | Feral Claw — SMT1, SJ, P1 | |
| 羽ばたき (はばたき) | Wing Flap — SMT1, SH, P1 (compendium also: Wing Buffet) | |
| 体当たり | Tackle — SMT1, SH, P1 | |
| 押し潰し | Squash — SMT1, SH, P1 | |
| 巻きつき | Razor Wire (SMT1) | fan datasets for SMT II/if use "Constrict" |
| 暴れまわり | Berserk — SMT1 | |
| 九十九針 | Needle Rush — SMT1, SJ, P1 | SH list has "99 Needles" (pairing inferred) |
| セクシーダンス | Sexy Dance — SMT1, P1 | |
| ハッピーステップ | Happy Step — SMT1 | |
| 子守唄 / 子守歌 | Lullaby — SMT1, SH, SJ, P1 | |
| 幸せの歌 | Joy Song — SMT1 | |
| パニックボイス | Panic Voice — SMT1, P1 (and Nocturne demon skill lists) | |
| バインドボイス | **Bind Voice** (SMT1, P1) / **Binding Cry** (SJ) | |
| パララアイ | Paral Eyes — SMT1, SH, P1 (compendium also: Stun Gaze) | |
| ペトラアイ | Petra Eyes — SMT1, SH, P1 (compendium also: Stone Gaze, Stona) | |
| デスタッチ | Deathtouch — SMT1, P1 | |
| デビルスマイル | Evil Smile — SMT1, P1 | |
| 悪魔のキス | **Devil's Kiss** (SMT1) / **Demon's Kiss** (P1) | |
| 死への道 | Death Road — SMT1 | |
| 死んでくれる？ | Die For Me! — SJ | |
| 水の壁 / 炎の壁 | Water Wall / Fire Wall — SMT1, SH, P1 | |
| 電撃 | Shock — SMT1, SH, SJ | |
| 会心 / 必殺 | Critical / Deadly Hit — SMT1 | compendium also maps 会心 to "Might" |
| 仲間呼び | Call Ally — SMT1 | |
| バエルの呪い | Bael's Curse — SMT1 (inflicts "Fly") | |
| ブラッドスチール | Blood Thief — SMT1 | |
| ファイアーボール / テール | Fireball / Tail — SMT1 | |
| 逃げる / 守る | Escape / Guard — SMT1 | |
| デスバウンド / ヒートウェイブ | Deathbound / Heat Wave — SH, SJ, P1 | |
| 雄叫び | War Cry — SJ, RK-PS2 | |
| 挑発 | **Taunt** (SJ) / **Provoke** (RK-PS2) | |
| 天罰 | Holy Wrath — SJ | |
| ランダマイザ | Debilitate — SJ | |
| 突撃 | Lunge — SJ (compendium also: Bash) | |
| メギドファイア | Megido Fire — RK-PS2 (Raidou 2) | |
| 八相発破 / 気合い / 瞑想 / 誘惑 | Hassohappa / Focus / Meditation / Seduce | in compendium; game not identified by my check |

- SMT1 status effects named in the tool's SMT1 skill data: Poison, Paralyze, Stone, Charm, Sleep, Panic, Bind, Mute, Happy, Fly, Curse, Freeze, Shock — [FT-SMT1 skill-data.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/skill-data.json)
- Soul Hackers 3DS status effects named in the tool's SH skill text: Poison, Paralyzed, Petrified, Charm, Sleep, Confusion, Bomb, Mark, Seal, Shock, Frozen, Undead; cure spells Patra/Me Patra (Sleep, Confusion), Paraladi, Petradi, Posumudi, Charmdi, Bombdi, Markdi — [FT-SH skill-data.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/skill-data.json)
- Skill names for SMT II, SMT if..., SMT NINE, Devil Summoner 1, Kyuuyaku and Majin Tensei in the tool (e.g. Rikaja, Tetra, Samakaja, Makanda, Jump Kick, Roundhouse Kick, Akasha Arts, Constrict) are FAN conventions modelled on the official romanisations; those games have no official English — [FT repo](https://github.com/aqiu384/megaten-fusion-tool)

### Inferences
- Any classic katakana spell not in the tables can be romanised by the same fixed rules visible above: マハ- contracts to "Ma-" (Maragi, Mabufu, Mazio, Mazan, Mamudo; but Mahama), -ダイン = "-dyne", -ラオ = "-lao", -ーラ = "-la", カーン = "-karn", カジャ = "-kaja", ンダ = "-nda", ディ = "-di", リカーム = "Recarm", ハ行 kept (Hama, Hapirma).
- Where the game being translated has both ハマ and ハンマ, the Soul Hackers 3DS pair Hama/Hanma is the only official model that keeps them distinct; where it has only ハンマ/マハンマ (as SMT I does), the SMT1 data's Hama/Mahama applies.
- For translated attack names the SMT1 forms (Stun Bite, Venom Bite, Stone Bite, Paral Eyes, Petra Eyes, Bind Voice, Panic Voice, Happy Step, Sexy Dance, Venom Breath) are the closest official match to a 1990s skill list; SJ's reworded forms (Binding Cry, Toxic Cloud, Poison Claw) are the alternates to record.

### Gaps
- Not found in any dataset: カンダ, 石化ブレス, 麻痺かみつき (as spelled), ジハード, 冥界波, 回転切り, ボムディ/マークディ (Japanese side), and any Giten/TRPG-specific skills (剣技-type and 覚醒 skills). Their official English, if any, is unknown.
- Per-game presence for Nocturne, SMT IV, SMT V and Raidou Remastered was only spot-checked, so "used by" under-reports those games.
- I could not read the wiki skill lists (megatenwiki / fandom "List of ... Skills") to cross-check the SMT1 and Soul Hackers names against a second source; only the Soul Hackers skill names quoted in a fandom-page search summary (Crescent Slash, Sneak Attack, Full Moon Queen, Estoma, Mapper) agreed with the tool.

## 4. Recurring system terms, stats, ailments and commands

### Takeaway
The core nouns are settled (Demon Summoning Program, COMP, Magnetite/MAG, Macca, Cathedral of Shadows, fusion, moon phases New / 1/8 ... Half ... 7/8 / Full), and SMT I-era stats are Strength, Intelligence, Magic, Vitality, Agility, Luck; battle-command wording, equipment-slot labels and the rendering of 仲魔 could not be confirmed from a source.

### Cited Findings

| Japanese | English | Status and source |
|---|---|---|
| 悪魔召喚プログラム | Demon Summoning Program | Wiki-standard, Japanese given on the page; debuted in Digital Devil Story: Megami Tensei; Devil Survivor uses "Demon Summoning App" — [fandom, Demon Summoning Program](https://megamitensei.fandom.com/wiki/Demon_Summoning_Program) (snippet) |
| マグネタイト | Magnetite, abbreviated MAG | [fandom, Magnetite](https://megamitensei.fandom.com/wiki/Magnetite) (snippet); "Magnetite" and "COMP" both occur in Soul Hackers 3DS skill text as paraphrased by the tool ("Summons one demon from the COMP without Magnetite cost"; skill name "MAG Drainer") — [FT-SH skill-data.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/skill-data.json) |
| マッカ | Macca | Currency name used for demon bargaining — [Giant Bomb, SMT: Devil Summoner](https://giantbomb.com/wiki/Games/Shin_Megami_Tensei_Devil_Summoner) (snippet; Japanese spelling not shown in the source) |
| 邪教の館 | Cathedral of Shadows (Jakyō no Yakata) | megatenwiki: recurring fusion location hosted by Mido, "the minister of the Cathedral"; becomes an app in SMT IV; SMT V calls its equivalent the World of Shadows; Devil Survivor has a "Cathedral of Shadows Program" — [megatenwiki, Cathedral of Shadows](https://megatenwiki.com/wiki/Cathedral_of_Shadows), [fandom, Fusion](https://megamitensei.fandom.com/wiki/Fusion) (snippets) |
| 業魔殿 | Goumaden | Devil Summoner-series fusion venue — [Giant Bomb, Cathedral of Shadows](https://www.giantbomb.com/cathedral-of-shadows/3035-2064/) (snippet) |
| 合体 / 悪魔合体 | fusion / demon fusion | SMT IV app is named "Demon Fusion" — [megatenwiki, Cathedral of Shadows](https://megatenwiki.com/wiki/Cathedral_of_Shadows) (snippet) |
| 2身合体 / 3身合体 | (normal) fusion / triple fusion | Tool UI pairs 2身合体 with "Forward Fusions" and uses "Triple" for three-demon charts; these are tool labels (FAN) — [FT translations.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/translations.json) |
| 月齢 | Moon Phase | Phase labels New, 1/8, 2/8, 3/8, Half, 5/8, 6/8, 7/8, Full on the Soul Hackers tables and icons — [megatenwiki, Moon Phase](https://megatenwiki.com/wiki/Moon_Phase) (snippet); "New Moon" in SMT1 skill effects (Estoma, Mapper last "until next New Moon") — [FT-SMT1 skill-data.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/skill-data.json) |
| 大破壊 | Great Cataclysm | Chosen for SMT1 iOS because Raidou Kuzunoha vs. The Soulless Army had already used it (Nich Maragos) — [Siliconera, 21 Mar 2014](https://www.siliconera.com/atlus-usa-like-localize-first-shin-megami-tensei/) |
| 種族 | race (also "Kin", "Clan" in older localisations) | megatenwiki Race page: 種族; notes "CLASS" on some SMT menus — [megatenwiki, Race](https://megatenwiki.com/wiki/Race) (snippet) |
| 属性 | alignment (also "element" when it means attack type) | Tool UI maps 属性 to "Element" in the resistance context — [FT translations.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/translations.json) |
| 悪魔 | demon | universal; SMT V also has a race labelled Devil (悪魔) — [FT-RACE](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/race-names.json) |
| 仲魔 | (see Gaps) | ja.wikipedia glosses 仲魔 as demons made into allies; no official English captured — [ja.wikipedia, 偽典・女神転生 東京黙示録](https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録) |

**Stats.** megatenwiki demon gameplay pages (snippet) show these official stat names by game — [megatenwiki, Gameplay pages e.g. Titan](https://megatenwiki.com/wiki/Gameplay:Titan), [Attis](https://megatenwiki.com/wiki/Gameplay:Attis), [Makami](https://megatenwiki.com/wiki/Gameplay:Makami), [Virtue](https://megatenwiki.com/wiki/Gameplay:Virtue):

| Game(s) | Stat set (English) |
|---|---|
| SMT, SMT II, SMT if... (Japanese 力・知恵・魔力・体力・速さ・運) | Strength, Intelligence, Magic, Vitality, Agility, Luck |
| Nocturne | Strength, Magic, Vitality, Agility, Luck |
| SMT IV / Apocalypse | Strength, Dexterity, Magic, Agility, Luck |
| SMT V | Strength, Vitality, Magic, Agility, Luck |
| Devil Summoner (Saturn/PSP), Soul Hackers 2, Persona 5 | Endurance in place of Vitality |

- The tool abbreviates the SMT1 set as St, In, Ma, Vi, Ag, Lu, with HP, MP and CP; Soul Hackers adds MG — [FT-SMT1 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/comp-config.json), [FT-SH comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/dssh/data/comp-config.json)
- Giten adds the parameters 直感, 精神力 and 加護 to the classic set, and uses 知恵 for the stat that governs how many skills are learned — [ja.wikipedia, 偽典・女神転生 東京黙示録](https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録)

**Ailments and attack types (Japanese<->English pairs that a source gives explicitly)** — [FT-ELEM](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/elem-names.json), [FT translations.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/translations.json):

| Japanese | English | Japanese | English |
|---|---|---|---|
| 毒 | Poison | 緊縛 | Bind |
| 魅了 | Charm | 魔封 | Mute |
| 睡眠 | Sleep | 混乱 | Panic (SMT IV family) / Confusion (SH text) |
| 風邪 | Sick | めまい | Daze |
| 火炎 | Fire | 氷結 | Ice |
| 電撃 | Electric (Elec) | 疾風 | Wind |
| 斬撃 | Slash | 打撃 | Strike |
| 貫通 | Pierce | 万能 | Almighty |
| 回復 | Recovery | 補助 | Support |
| 状態異常 | Ailment | 耐性 | Resistances |

- SMT1 damage/resistance categories in the tool: sword, gun, fire, ice, elec, force, nerve, expel, death, curse, bind, rush, punch, flying — [FT-SMT1 comp-config](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/comp-config.json)
- Per-game English ailment sets: SMT1 Poison, Paralyze, Stone, Charm, Sleep, Panic, Bind, Mute, Happy, Fly, Curse, Freeze, Shock; SJ Poison, Paralyze, Stone, Strain, Sleep, Charm, Mute, Fear, Bomb, Rage; SMT IV Bind, Panic, Poison, Sick, Sleep (+ Charm, Daze, Mute in IV Apocalypse); SMT V Charm, Seal, Panic, Poison, Sleep, Mirage — [FT-SMT1 skill-data](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/skill-data.json), [FT smtsj](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smtsj/data/comp-config.json), [FT smt4f](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt4f/data/comp-config.json), [FT smt5](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt5/data/comp-config.json)
- SMT1 iOS text constraints, relevant to any classic-engine UI: a hard limit of four lines of 28 characters per window, a font that could not be changed, extra windows added as the workaround; many SMT IV terms were reused and later games' callbacks were preserved word for word (Nich Maragos, editor; Mai Namba, translator) — [Siliconera, 21 Mar 2014](https://www.siliconera.com/atlus-usa-like-localize-first-shin-megami-tensei/)

### Inferences
- Classic ailment mapping most consistent with official usage: 毒 Poison, 麻痺 Paralyze (SMT1/SJ) or Paralyzed (SH), 石化 Stone (SMT1/SJ) or Petrified (SH), 魅了 Charm, 睡眠 Sleep, 混乱 Panic (mainline) or Confusion (SH), 緊縛 Bind, 魔封 Mute, 幸福 Happy, 呪い Curse, FLY Fly. The 麻痺/石化/幸福/呪い/FLY pairings are inferred from the effect names plus general knowledge; the source gives the English names but not the kanji for those five.
- 衝撃 = Force, 破魔 = Expel, 呪殺 = Death, 神経 = Nerve, 精神 = Mind are the standard pairings (RECOLLECTION); the SMT1 category list above confirms the English side only.
- Stat mapping for the classic six: 力 Strength, 知恵 Intelligence, 魔力 Magic, 体力 Vitality, 速さ Agility, 運 Luck. The wiki confirms the English set and its order; the one-to-one kanji pairing is inferred from the fixed order.
- RECOLLECTION, unverified: ターミナル = Terminal; アームターミナル = Arm Terminal; 回復の泉 = healing spring / "Spring of Life"-type names vary by game; 魔界 = "the Expanse" in SMT IV; 金剛神界 = "Diamond Realm" (SMT IV Apocalypse DLC title "Messiahs in the Diamond Realm"). All need checking against a game script before adoption.

### Gaps
- 仲魔: no official English string captured. Atlus localisations are generally said to use plain "demon(s)"/"ally" rather than a coined word, but I found no source confirming this.
- Battle commands (たたかう/FIGHT, AUTO, TALK, ESCAPE, MAGIC, SUMMON, RETURN, GUARD, ITEM, SWORD, GUN), 攻撃回数, equipment-slot labels, 瀕死/死 (Dying/Dead), 剣合体 (sword fusion), 悪魔会話/交渉, 回復道場: no English source located. megatenwiki's Balm of Life entry does use the pair "Death or Dying" for SMT (see section 5), which suggests DYING for 瀕死.
- Japanese names for the nine moon phases (新月, 1/8 ... 満月) were not shown in any source I could read; the English labels are confirmed only for Soul Hackers 3DS and (New Moon) SMT1.
- No source fetched for official stat-name strings in the SMT1 iOS UI itself (the wiki's Strength/Intelligence/Magic/Vitality/Agility/Luck may be normalised wiki wording).

## 5. Classic consumables and item names

### Takeaway
The staple recovery items have fixed official names: 傷薬 Medicine, 魔石 Life Stone, 宝玉 Bead, チャクラドロップ Chakra Drop, チャクラポット Chakra Pot, ソーマ Soma, ディスポイズン Dis-Poison, and, correcting the brief, 反魂香 is **Balm of Life** while 道返玉 / 地返しの玉 is **Revival Bead**. The SMT1 data adds official-lineage names for 1990s cure items, gems, throwables and weapons.

### Cited Findings

**Table 5A. Recovery and cure items.** Confidence: high where two sources agree.

| Japanese | Reading | Official English | Sources and notes |
|---|---|---|---|
| 傷薬 | きずぐすり | Medicine | [megatenwiki, Translations in SMT V: Vengeance/Items](https://megatenwiki.com/wiki/Translations_in_Shin_Megami_Tensei_V:_Vengeance/Items) (snippet; literal gloss "Vulnerary"); SMT1 list — [FT-SMT1 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/jap-drops.json) |
| 魔石 | ませき | Life Stone | megatenwiki SMT V table (snippet; literal gloss "Magic Stone"); also paired in [FT smt9 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt9/data/jap-drops.json) |
| 宝玉 | ほうぎょく | Bead | megatenwiki SMT V table (snippet; literal "Precious Jade"); SMT1 list — [FT-SMT1 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/jap-drops.json) |
| 道返玉 / 地返しの玉 | ちがえしのたま | Revival Bead | megatenwiki SMT V table writes 道返玉; its item module writes 地返しの玉 ("revives a dying ally at 1/4 HP") — [megatenwiki, Module:Data/Item/smtn](https://megatenwiki.com/wiki/Module:Data/Item/smtn) (snippet); fandom gives 地返しの玉 and notes Persona 2: Eternal Punishment called it "Ball of Returning" — [fandom, Revival Bead](https://megamitensei.fandom.com/wiki/Revival_Bead) (snippet); both kanji forms -> Revival Bead in [FT smt2](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt2/data/jap-drops.json) / [FT smtif](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smtif/data/jap-drops.json) |
| 反魂香 | はんごんこう | Balm of Life | [megatenwiki, Balm of Life](https://megatenwiki.com/wiki/Balm_of_Life) (snippet; literal "Resurrection Incense"; in SMT it revives from "Death or Dying" with a 1-in-128 failure chance); also [FT smt2 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt2/data/jap-drops.json) |
| チャクラドロップ | — | Chakra Drop | [megatenwiki, Chakra Drop](https://megatenwiki.com/wiki/Chakra_Drop) (snippet); [fandom, List of SMT: if... Items](https://megamitensei.fandom.com/wiki/List_of_Shin_Megami_Tensei:_if..._Items) (snippet) |
| チャクラポット | — | Chakra Pot | fandom if... item list (snippet); [FT smt9 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt9/data/jap-drops.json) |
| ソーマ | — | Soma | fandom if... item list (snippet); megatenwiki "Items in Shin Megami Tensei" lists Soma — [megatenwiki](https://megatenwiki.com/wiki/Items_in_Shin_Megami_Tensei) (snippet) |
| ディスポイズン | — | Dis-Poison | [megatenwiki, Dis-Poison](https://megatenwiki.com/wiki/Dis-Poison) (snippet); SMT1 list |
| ディスパライズ | — | Dis-Stun | SMT1 list — [FT-SMT1 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/jap-drops.json) |
| ディストーン | — | Dis-Stone | SMT1 list |
| ディスチャーム | — | Dis-Charm | [FT smtif jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smtif/data/jap-drops.json) (fan dataset, but the form matches the official Dis- series) |
| マッスルドリンコ | — | Muscle Drink | SMT1 list |
| 聖水 | せいすい | Holy Water | SMT1 list |
| 牛黄丹 | ごおうたん | Ox Bezoar | SMT1 list |
| 魂返り | たまがえり | Soul Return | SMT1 list |
| 冥土の土産 | めいどのみやげ | Truth | SMT1 list (odd rendering; verify in game) |
| (Magic Bottle) | — | Magic Bottle | megatenwiki SMT item list: "restores 5 MP to all allies"; Japanese not shown (魔法ビン presumed) — [megatenwiki, Items in Shin Megami Tensei](https://megatenwiki.com/wiki/Items_in_Shin_Megami_Tensei) (snippet) |
| 力の香, 魔力の香 ... 速さの香, 運の香 | ちからのこう ... | "... Incense" | Japanese names from the fandom if... list, which notes Incense can only be used on humans (snippet); the tool's SMT II fan data abbreviates them "Ag Incense", "Lu Incense" — [FT smt2 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt2/data/jap-drops.json) |

**Table 5B. Other SMT1 item names (Japanese -> English as stored in the tool's SMT1 drop list).** Source: [FT-SMT1 jap-drops.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/jap-drops.json). Confidence: medium (provenance presumed iOS; several entries are visibly abbreviated to fit a short field).

- Spell stones: アギラオストーン Agilao Stone; ジオンガストーン Zionga Stone; マハジオストーン Mazio Stone; マハブフストーン Mabufu Stone; マハラギストーン Maragi Stone.
- Thrown / use items: ハンドグレネード Hand Grenade; 火炎ビン Molotov; 毒薬ビン Toxic Bottle; 煙幕弾 Smoke Bomb; 毒矢 Poison Arrow; 封魔の鈴 Sealing Bell; 秘孔針 Curse Needle; 蟲毒皿 Kodoku Plate; 魔浄扇 Majousen; 阿弥陀数珠 Amida Beads; 独鈷杵 Vajra; 飛行三鈷 Higyo Sanko; チャーム Charm; ロザリオ Rosario; ペンタグラム Pentagram; エンゼルヘアー Angel Hair.
- Gems: アクアマリン Aquamarine; アメジスト Amethyst; エメラルド Emerald; オニキス Onyx; オパール Opal; ガーネット Garnet; サファイア Sapphire; ターコイズ Turquoise; ダイヤモンド Diamond; トパーズ Topaz; パール Pearl; ルビー Ruby.
- Swords and melee: アセイミナイフ Athame; アタックナイフ Attack Knife; カムドの剣 Kamudo Sword; クチナワの剣 Kuchinawa; クラウソナス Claim Solais; グラディウス Gladius; ゲイボルグ Gae Bolg; スティンガー Stinger; スパイクロッド Spiked Rod; ソニックブレード Sonic Blade; ソルブレイド Sol Blade; ルナブレイド Luna Blade; チェーンソー Chainsaw; デスブリンガー Deathbringer; トンファー Tonfa; バトルハンマー Warhammer; バルハラソード Valhalla; ブリューナク Brionac; プラズマソード Plasma Sword; マチェット Machete; ランスオブカース Cursed Lance; ロンギヌス Longinus; ロータスワンド Lotus Wand; 七星剣 7-Star Sword; 三節棍 Sanjiegun; 九尾のムチ Cat-o-9Tails; 備前の短刀 Bizen Blade; 備前長船 Osafune; 八束の剣 Yatsuka; 冥府破月 Meifu Hazuki; 天沼矛 Ameno Nuhoko; 妖刀ニヒル Nihil Sword; 巴の薙刀 Tomoe Sword; 模造刀 Fake Sword; 無銘の刀 Nameless; 紅蓮のムチ Blaze Whip; 雷電のムチ Storm Whip; 菊水の小太刀 Kikusui; 覇王の剣 Dynast Sword; 錬気の剣 Spirit Sword; 阿修羅の手 Asura's Palm; 首狩りスプーン Headhunter; 魔剣ムラマサ Muramasa.
- Guns: ニューナンブ New Nambu; ベレッタ９２Ｆ Beretta 92F; ＭＰ５マシンガン MP5 SMG; ドラゴンＡＴＭ Dragon ATM.

- The tool's item names for SMT II, SMT if... and SMT NINE are FAN and partly unreliable (the SMT II file maps 通常弾 to "Spike Rod" and 如来像 to "Ame no Murakumo"; the NINE file maps 童子切安綱 to "Thick Rope"), so only entries that match an official series form were used above — [FT smt2 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt2/data/jap-drops.json), [FT smt9 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt9/data/jap-drops.json)
- Other fan-dataset pairs worth knowing because they mirror official forms: 破魔矢 Expel Arrow; 光の弾丸 Light Bullets; 闇の弾丸 Dark Bullets; メデューサの弾 Medusa Rounds; ショットシェル Shot Shells; プルトニウム弾 Plutonium; 金丹 Kintan; 施餓鬼米 Segaki Rice; ヒランヤ Hiranya; アミュレット Amulet; 将門の刀 Masakado's Katana; ヒノカグツチ Hinokagutsuchi; 天叢雲 Ame no Murakumo; 倶利伽羅の剣 Kurikara's Sword — [FT smt2 jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt2/data/jap-drops.json), [FT smtif jap-drops](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smtif/data/jap-drops.json) (FAN)

### Inferences
- Atlus's item pattern: transliterate katakana product names (Dis-Poison, Chakra Drop, Soma), but *rename* kanji items with an established English label rather than translate them literally (魔石 is Life Stone, not "Magic Stone"; 宝玉 is Bead; 反魂香 is Balm of Life; 道返玉 is Revival Bead). A translator should look the kanji item up rather than translate it.
- 宝玉輪 = Bead Chain is the standard pairing (RECOLLECTION; Nocturne/SMT IV); no source I could read printed the kanji next to the English.
- The "Dis-" series in SMT1 uses Dis-Stun for ディスパライズ; later games' forms for the same item were not captured, so Dis-Stun vs "Dis-Paralyze" is unresolved.

### Gaps
- Not found: official English for 神経弾, 閃光弾 and other 1990s ammunition types, 八角鏡, イワクラの水, 魔法ビン (kanji pairing), きずぐすり (kana spelling variant), "Revival Gem" (no dataset or snippet contains it), 魔貨.
- megatenwiki's "Items in Shin Megami Tensei" page is a stub per the search summary, and the fandom "List of Shin Megami Tensei Items" page (the fullest SMT I list) could not be opened.
- Soul Hackers 3DS item names were not collected (the tool has no item file for it).

## 6. Demon name spelling conventions

### Takeaway
Atlus spells demons in the source mythology's own Latin-alphabet form without diacritics or macrons, hyphenates many (not all) Japanese deity compounds, and has revised a visible minority of names over time; SMT V / Vengeance, Nocturne HD and Raidou Remastered are the current reference set, and the fusion-tool compendium (778 names with Japanese) plus megatenwiki's per-game "Translations in ..." pages are the most complete lookups.

### Cited Findings

**Table 6A. Names where official games disagree** (Japanese | English forms with the official games whose demon list contains that exact spelling). Source: [FT-DEMON](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/demon-names.json) cross-checked against each game's `demon-data.json` in the [FT-game folder](https://github.com/aqiu384/megaten-fusion-tool/tree/master/src/app). Confidence: high (exact-string matches). "NOC" here means the tool's Nocturne list, which was updated to HD Remaster names ("smt3 hd localization", "smt3 hd names localization" commits) — [FT commit history](https://github.com/aqiu384/megaten-fusion-tool/commits/master/src/app/smt3/data/demon-data.json).

| Japanese | Most recent form | Other official forms |
|---|---|---|
| ジャックランタン | **Jack-o'-Lantern** (NOC, SMT5, RK-R, P5) | Pyro Jack (SMT1, SH, SJ, SMT4, SMT4A, RK-PS2, P1) |
| ヤマタノオロチ | **Yamata-no-Orochi** (SMT1, SMT5, RK-R, P5) | Orochi (SH, SJ, SMT4, SMT4A, RK-PS2) |
| タケミカヅチ | **Take-Mikazuchi** (SMT1, NOC, SMT4, SMT4A, P1) | Mikazuchi (in compendium; older release) |
| スサノオ | **Susano-o** (SH, SMT4, SMT4A, RK-R, Raidou 2) | Susano-O (SJ, Raidou 1 PS2) |
| アメノウズメ | **Ame-no-Uzume** (SMT1, NOC, SMT5, P5) | Ame no Uzume (SJ, SMT4, SMT4A, P1) |
| クシナダヒメ | **Kushinada-Hime** (SMT1, SMT4, SMT4A, SMT5) | Kushinada (SH, NOC, P5) |
| ヒトコトヌシ | **Hitokotonushi** (SMT1, SH, RK-R) | Hitokoto-Nushi (SMT4, SMT4A); Hitokotonusi (RK-PS2) |
| オオヤマツミ | **Oyamatsumi** (SMT5, RK-R) | Ouyamatsumi (RK-PS2) |
| オオクニヌシ | **Okuninushi** (NOC, SMT4, SMT5, RK-R, P5) | Oukuninushi (Raidou 2 PS2) |
| クラマテング | **Kurama Tengu** (NOC, SJ, SMT4, SMT5, RK-R, P5) | Kurama (RK-PS2) |
| ヨモツイクサ | **Yomotsu-Ikusa** (NOC, SMT4, SMT4A, RK-R) | Ikusa (SH, RK-PS2) |
| ヨモツシコメ | Yomotsu-Shikome (NOC) | Shikome (SMT4, SMT4A) |
| クシミタマ | **Kushi Mitama** (RK-R, P5) | Kusi Mitama (SH, NOC, SJ, Raidou 2) |
| ライジュウ | Raiju (NOC, SJ, RK-PS2, RK-R) | Raijuu (SMT4, SMT4A) |
| コロポックル | **Koropokkur** (SMT5, RK-R, Raidou 2) | Koropokkuru (SH, P5) |
| セイテンタイセイ | (none in SMT5) | Seiten Taisei (SMT1, P1); Wu Kong (SH, SJ, SMT4, SMT4A); Qitian Dasheng (NOC) |
| ゲンブ | **Xuanwu** (NOC, SMT5) | Genbu (SMT1, SH, P1, P5); Gui Xian (SJ, SMT4, SMT4A) |
| スザク | **Zhuque** (NOC, SMT5) | Suzaku (SH, P1, P5) |
| ビャッコ | **Baihu** (NOC, SJ, SMT4, SMT4A, SMT5) | Byakko (SH, P1, P5) |
| セイリュウ | **Qing Long** (NOC, SMT5, RK-R) | Long (SJ, SMT4, SMT4A, Raidou 2); Seiryu (SH, P5); Seiryuu (P1) |
| コウリュウ | **Huang Long** (SJ, SMT4, SMT4A, SMT5, RK-R) | Kohryu (Raidou 2 PS2, P5) |
| ナタタイシ | **Nezha Taizi** (SMT5) | Nata Taishi (SH, SMT4, SMT4A); SMT1 has ナタク = Nezha |
| トウテツ | Taotie (SMT1, NOC, SJ, SMT4, RK) | Tao Tie (fan datasets only) |
| ギリメカラ | **Girimekhala** (NOC, SMT5) | Girimehkala (SMT1, SH, SJ, SMT4, SMT4A, P5) |
| グルル | **Gurulu** (NOC, SMT5) | Gurr (SMT1, SH, SJ, SMT4, SMT4A) |
| クイーンメイブ | **Queen Medb** (SMT5) | Queen Mab (NOC, SMT4, SMT4A, P5) |
| ナーガラジャ | **Naga Raja** (NOC, SMT5, RK-R) | Raja Naga (SMT1, RK-PS2, P5) |
| ヤクシニー | **Yakshini** (SMT5) | Yaksini (SMT1, NOC, P5) |
| ラクシュミ | **Lakshmi** (SMT1, SH, NOC, SMT4, SMT5, P1, P5) | Laksmi (SJ; also PS2 Nocturne per megatenwiki) |
| ミトラ | **Mitra** (SH, NOC, SJ, SMT4, SMT5, P5) | Mithra (PS2 Nocturne per megatenwiki) |
| モー・ショボー | **Muu Shuwuu** (SMT5, RK-R) | Moh Shuvuu (SJ, SMT4, SMT4A, RK-PS2) |
| ヘカトンケイル | **Hecatoncheires** (SMT5, P5) | Hekatoncheires (SMT4, SMT4A) |
| マリシテン | Marici (SH, SMT4, SMT5) | Marishiten (SMT4A) |
| イフリート | Efreet (NOC, SMT5) | Ifrit (fan datasets only) |
| ハニエル | Aniel (SJ, SMT4, SMT4A) | Haniel (fan datasets only) |
| ニーズホッグ | Nidhoggr (SJ) | Niddhoggr (SMT4, SMT4A) |
| コープス | Corpses (SMT1, SMT4A) | Corpse (SMT4) |
| テンプルナイト | Holy Knight (SMT1) | Temple Knight (fan, SMT II) |
| チロンヌプ | Cironnup (SMT5) | Chironnupu (SMT4A) |
| デモニホ | Demonee-Ho (SMT4, SMT4A) | Demonee-ho (SJ) |

- megatenwiki confirms that "numerous demon names" were changed between PS2 Nocturne and the HD Remaster, giving Mithra -> Mitra and Laksmi -> Lakshmi as examples — [megatenwiki, Nocturne HD Remaster](https://megatenwiki.com/wiki/Nocturne_HD_Remaster) (snippet)
- Sega of America's Nocturne HD team was told to avoid unnecessary changes but made several retcons, "most noticeably" to certain demon names, to keep the lore accurate (Josh Malone, lead editor); the original 2004 localisation pre-dated the team's formal rules for cross-game consistency (James Kuroki, localisation producer) — [VICE, 28 May 2021](https://www.vice.com/en/article/what-its-like-updating-a-classic-like-shin-megami-tensei-nocturne-for-2021/)
- For the Persona PSP remake, the stated goal was authenticity to the Japanese version, with characters and Personas keeping their original names (Nich Maragos, Yu Namba) — [Game Developer (Gamasutra) interview](https://www.gamedeveloper.com/game-platforms/interview-atlus-talks-translating-i-shin-megami-tensei-persona-i-for-psp) (search summary only; article not opened)

**Table 6B. The names asked about, and other single-spelling classics.** Source: [FT-DEMON](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/demon-names.json). Confidence: high (one English form in every dataset that has the demon).

| Japanese | English | Japanese | English |
|---|---|---|---|
| ケルベロス | Cerberus | ジャックフロスト | Jack Frost |
| ピクシー | Pixie | アークエンジェル | Archangel |
| ガキ | **Preta** (not "Gaki") | オニ | Oni |
| ヌエ | Nue | ツチグモ | Tsuchigumo |
| アマテラス | Amaterasu | マサカド | Masakado |
| ルシファー | Lucifer (ルシフェル = Helel) | ベルゼブブ | Beelzebub |
| アスタロト | Astaroth | ミカエル | Michael |
| メタトロン | Metatron | ヴィシュヌ | Vishnu |
| シヴァ | Shiva | インドラ | Indra |
| ロキ | Loki | オーディン | Odin |
| セト | Seth | トール | Thor |
| ガブリエル / ラファエル / ウリエル | Gabriel / Raphael / Uriel | サタン | Satan |
| エンジェル | Angel | プリンシパリティ | Principality |
| パワー | Power | ヴァーチャー | Virtue |
| ドミニオン | Dominion | ソロネ (トロネ) | Throne |
| ケルプ | Cherub | セラフ | Seraph |
| カーシー | Cu Sith | ケットシー | Cait Sith |
| クーフー・リン (クー・フーリン) | Cu Chulainn | タム・リン | Tam Lin |
| ケツアルカトル | Quetzalcoatl | テスカトリポカ (SMT I: テトカトリポカ) | Tezcatlipoca |
| ハクタク | Bai Ze | カハク | Hua Po |
| ホウオウ | Feng Huang | キリン | Qilin |
| セイオウボ | Xi Wangmu | コウテイ | Huang Di |
| ジョカ | Nuwa | フケイ (フーシー) | Fuxi |
| ショクイン | Zhu Yin | シュウ | Chi You |
| コカクチョウ | Gu Huo Niao | ショウキ | Zhong Kui |
| ヤタガラス | Yatagarasu | イヌガミ | Inugami |
| ネコマタ | Nekomata | オニ系: キンキ / スイキ / フウキ / オンギョウキ | Kin-Ki / Sui-Ki / Fuu-Ki / Ongyo-Ki |
| シュテンドウジ | Shuten Doji | イバラギドウジ | Ibaraki Doji |
| ビシャモンテン / コウモクテン / ゾウチョウテン / ジコクテン | Bishamonten / Koumokuten / Zouchouten / Jikokuten | フドウミョウオウ | Fudou Myouou |
| タケミナカタ | Take-Minakata | キクリヒメ | Kikuri-Hime |
| スクナヒコナ | Sukuna-Hikona | オモイカネ | Omoikane |
| サルタヒコ | Sarutahiko | コトシロヌシ | Kotoshironushi |
| ヒノカグツチ | Hinokagutsuchi | アラハバキ | Arahabaki |
| ミシャグジさま | Mishaguji | イザナギ / イザナミ | Izanagi / Izanami |
| ツクヨミ | Tsukuyomi | ヤマトタケル | Yamato-Takeru |
| ヨシツネ | Yoshitsune | だいそうじょう | Daisoujou |
| リリス / リリム | Lilith / Lilim | サキュバス / インキュバス | Succubus / Incubus |
| ベリアル / ネビロス | Belial / Nebiros | アリス | Alice |
| アスモデウス | Asmodeus | アザゼル | Azazel |
| アバドン | Abaddon | マーラ | Mara |
| バエル / バアル | Bael / Baal | モロク | Moloch |
| サマエル | Samael | マンセマット | Mastema |
| ヘルズエンジェル | Hell Biker | ジャアクフロスト | Black Frost |
| キングフロスト | King Frost | モスマン | Mothman |
| カーリー | Kali | ドゥルガー (ドルガー) | Durga |
| パールヴァティ | Parvati | ガネーシャ | Ganesha |
| ハヌマーン | Hanuman | ガルーダ | Garuda |
| ヴリトラ | Vritra | ラーヴァナ | Ravana |
| ヤクシャ / ラクシャーサ | Yaksha / Rakshasa | ピシャーチャ | Pisaca |
| ヴェータラ | Vetala | ダーキニー | Dakini |
| フェンリル | Fenrir | ヨルムンガント | Jormungandr |
| フレスベルグ | Hresvelgr | スルト | Surt |
| ヴァルキリー | Valkyrie | ヘル | Hel |
| オルトロス | Orthrus | キマイラ | Chimera |
| グリフォン | Gryphon | ユニコーン | Unicorn |
| スライム | Slime | レギオン | Legion |
| グール | Ghoul | ゾンビ | Zombie |
| ゴースト | Ghost | ファントム | Phantom |
| シルフ / ウンディーネ / サラマンダー / ノーム | Sylph / Undine / Salamander / Gnome | エアロス / アクアンズ / フレイミーズ / アーシーズ | Aeros / Aquans / Flaemis / Erthys |
| アラミタマ / ニギミタマ / サキミタマ | Ara Mitama / Nigi Mitama / Saki Mitama | ウロボロス | Ouroboros |

**List 6C. Complete SMT1 roster as stored in the tool (Japanese = English).** Source: [FT-SMT1 jap-demons.json](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/smt1/data/jap-demons.json). Confidence: medium-high (provenance presumed iOS). This is the single most useful list for a 1990s roster, including the human enemy types.

T93G, T95C-P, T95D (unchanged); おしち=Oshichi; おにじょろう=Oni Jorou; きょうしんしゃ=Fanatic; しょけいライダー=Death Rider; ちんぴら=Hoodlum; とっこうたい=Suicide Unit; はかいそう=Fallen Monk; やくざ=Yakuza; やみほうし=Dark Priest; アクアンズ=Aquans; アグニ=Agni; アサシン=Assassin; アズミ=Azumi; アツユ=Souyou; アトラス=Atlas; アナンタ=Ananta; アバドン=Abaddon; アプサラス=Apsaras; アメノウズメ=Ame-no-Uzume; アラハバキ=Arahabaki; アンドラス=Andras; アークエンジェル=Archangel; アーシーズ=Erthys; イソラ=Isora; イツァム・ナー=Itzamna; イバラギドウジ=Ibaraki Doji; インキュバス=Incubus; インドラ=Indra; インドラジット=Indrajit; インプ=Imp; ウェンディゴ=Wendigo; ウオッチャー=Watcher; ウリエル=Uriel; ウンディーネ=Undine; エアロス=Aeros; エルフ=Elf; エンジェル=Angel; オオモノヌシ=Oumononushi; オセ=Ose; オバタリオン=Obattarion; オベロン=Oberon; オルトロス=Orthrus; オロバス=Orobas; オンコット=Onkot; オーカス=Orcus; オーク=Orc; オーディン=Odin; カワンチャ=Kwancha; カーシー=Cu Sith; カーリー=Kali; ガキ=Preta; ガネーシャ=Ganesha; ガブリエル=Gabriel; ガミジン=Gamigin; ガルーダ=Garuda; ガンガー=Ganga; ガンダルバ=Gandharva; キクリヒメ=Kikuri-Hime; キマイラ=Chimera; キャク=Cyak; キリン=Qilin; キンナラ=Kinnara; キンナリー=Kinnari; ギリメカラ=Girimehkala; クグツ=Kugutsu; クシナダヒメ=Kushinada-Hime; クラーケン=Kraken; クーフー・リン=Cu Chulainn; グリフォン=Gryphon; グルル=Gurr; グレムリン=Gremlin; グール=Ghoul; ケツアルカトル=Quetzalcoatl; ケルピー=Kelpie; ケルプ=Cherub; ケルベロス=Cerberus; ゲンブ=Genbu; コウモクテン=Koumokuten; コカクチョウ=Gu Huo Niao; コカトライス=Cockatrice; コトシロヌシ=Kotoshironushi; コボルト=Kobold; コロンゾン=Choronzon; コワトリクエ=Coatlicue; コープス=Corpses; ゴズキ=Gozuki; ゴブリン=Goblin; ゴルゴン=Gorgon; ゴースト=Ghost; サイクロプス=Cyclops; サウォバク=Sawo Bhaku; サキュバス=Succubus; サマエル=Samael; サラスヴァティ=Sarasvati; サラマンダー=Salamander; サルタヒコ=Sarutahiko; サンキ=Shanhui; サンニ・ヤカー=Sanni Yaka; サーペント=Serpent; シェイド=Shade; シトリー=Sytry; シュテンドウジ=Shuten Doji; シルフ=Sylph; シヴァ=Shiva; ジコクテン=Jikokuten; ジャイアント=Giant; ジャターユ=Jatayu; ジャックフロスト=Jack Frost; ジャックランタン=Pyro Jack; スキャナー=Scanner; スキュラ=Scylla; ストーンカ=Stonka; スパルトイ=Spartoi; スライム=Slime; セイテンタイセイ=Seiten Taisei; セイレーン=Siren; センコ=Senko; センリ=Senri; ソロネ=Throne; ゾウチョウテン=Zouchouten; ゾンビ=Zombie; ゾンビアーミー=Army Zombie; ゾンビコップ=Zombie Cop; タケミカヅチ=Take-Mikazuchi; タケミナカタ=Take-Minakata; タマモ=Tamamo; タムズ=Tammuz; タム・リン=Tam Lin; タンキ=Tan-Ki; ターラカ=Taraka; ダゴン=Dagon; ダーキニー=Dakini; チュルルック=Celuluk; ツチグモ=Tsuchigumo; テトカトリポカ=Tezcatlipoca; テング=Tengu; テンプルナイト=Holy Knight; デカラビア=Decarabia; トゥルダク=Turdak; トウテツ=Taotie; トロール=Troll; ドミニオン=Dominion; ドリアード=Dryad; ドワーフ=Dwarf; ドンコウ=Tun Kou; ナイトメア=Nightmare; ナガスネヒコ=Nagasunehiko; ナタク=Nezha; ナラシンハ=Narasimha; ナンディ=Nandi; ナーガ・ラジャ=Raja Naga; ニオウ=Niou; ニ・カロン=Calon Arang; ヌエ=Nue; ネコマタ=Nekomata; ノッカー=Knocker; ノーム=Gnome; ハクタク=Bai Ze; ハヌマーン=Hanuman; ハリティー=Hariti; ハーピー=Harpy; バイブ・カハ=Badb Catha; バエル=Bael; バジリスク=Basilisk; バックベアード=Backbeard; バロン=Barong; バーベガジ=Barbegazi; パピルサグ=Pabilsag; パワー=Power; ヒトコトヌシ=Hitokotonushi; ヒノカグツチ=Hinokagutsuchi; ビシャモンテン=Bishamonten; ビッグフット=Bigfoot; ビットボール=Bit Ball; ピクシー=Pixie; ピシャーチャ=Pisaca; ファハン=Fachan; ファフニール=Fafnir; ファントム=Phantom; フェニックス=Phoenix; フェンリル=Fenrir; フォルネウス=Forneus; フケイ=Fuxi; フドウミョウオウ=Fudou Myouou; フラロウス=Flauros; フリアイ=Furiae; フルーレティ=Fleurety; フレイミーズ=Flaemis; フレスベルグ=Hresvelgr; ブッカブー=Bugaboo; ブラウニー=Brownie; ブラックウーズ=Black Ooze; プルシキ=Purski; ベイコク=Baykok; ベリス=Berith; ベルゼブブ=Beelzebub; ペクヨン=Baek Young; ペンドラゴン=Pendragon; ホウオウ=Feng Huang; ホブゴブリン=Hobgoblin; ボディコニアン=Bodyconian; ボーグル=Bogle; マハカーラ=Mahakala; マヤ=Maya; マルコキアス=Marchosias; マンイーター=Man Eater; マンティコア=Manticore; マーラ=Mara; ミシャグジさま=Mishaguji; メイガス=Magus; メズキ=Mezuki; モウリョウ=Mou-Ryo; モムノフ=Momunofu; ヤクシニー=Yaksini; ヤクシャ=Yaksha; ヤタガラス=Yatagarasu; ヤマ=Yama; ヤマタノオロチ=Yamata-no-Orochi; ユニコーン=Unicorn; ユルング=Yurlungur; ラクシャーサ=Rakshasa; ラクシュミ=Lakshmi; ラクチャランゴ=Rakcharango; ラケー=Lakhe; ラファエル=Raphael; ラミア=Lamia; ラルウァイ=Larvae; ランダ=Rangda; ラーヴァナ=Ravana; リッチ=Lich; リリム=Lilim; ルサールカ=Rusalka; レオナルド=Leonard; レギオン=Legion; レディーゾンビ=Zombie Lady; レムルース=Lemur; ロア=Loa; ロキ=Loki; ワイアーム=Wyrm; ワイバーン=Wyvern; ワーウルフ=Werewolf; ワーキャット=Werecat; ワードッグ=Weredog; ワーム=Worm; ヴァンパイア=Vampire; ヴァーチャー=Virtue; ヴィシュヌ=Vishnu; ヴェータラ=Vetala; ヴリトラ=Vritra.

**Most complete official-name compendium sources**
- Fusion Tools compendium: 778 English demon names, 2,080 skill names and ~96 race/arcana names, each with the Japanese string, covering the localised mainline, Devil Summoner, Persona and Devil Survivor games — [FT-DEMON](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/demon-names.json), [FT-SKILL](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/skill-names.json), [FT-RACE](https://raw.githubusercontent.com/aqiu384/megaten-fusion-tool/master/src/app/compendium/data/race-names.json); live tool list of supported games — [repo README](https://github.com/aqiu384/megaten-fusion-tool)
- megatenwiki "Translations in <game>" pages (Japanese, official English, literal gloss; exist for SMT V: Vengeance incl. an Items sub-page, Persona 3 Reload, Digital Devil Saga 1 and 2, Devil Children) and its per-game "Items in ..." and "Gameplay:<demon>" pages — [megatenwiki, Translations in SMT V: Vengeance](https://megatenwiki.com/wiki/Translations_in_Shin_Megami_Tensei_V:_Vengeance) (snippet; requires a normal browser)
- Official English system pages that surfaced but were not opened: [Atlus, Strange Journey Redux system page](https://atlus.com/strangejourney/system.html); [Sega Asia, SMT V: Vengeance system page (English)](https://asia.sega.com/megaten5/vengeance/en/system/)

### Inferences
Rules of thumb read off the data above (my synthesis, not an Atlus statement):
1. **Source-language spelling, plain ASCII.** Non-Japanese figures take the scholarly Latin spelling of their own tradition with diacritics stripped: Cu Chulainn, Quetzalcoatl, Hresvelgr, Jormungandr, Xi Wangmu, Kali, Vritra. No macrons, accents or apostrophe-marked long vowels appear anywhere in the 778-name list.
2. **Chinese figures use pinyin-style names**, increasingly so over time (Bai Ze, Feng Huang, Hua Po, Taotie, Zhu Yin, Huang Long; the four holy beasts became Xuanwu / Zhuque / Baihu / Qing Long in Nocturne HD and SMT V). Older releases and Persona keep Japanese readings (Genbu, Suzaku, Byakko, Seiryu, Seiten Taisei, Kohryu).
3. **Japanese deity and yokai compounds are often hyphenated at the morpheme joint**: Take-Mikazuchi, Take-Minakata, Ame-no-Uzume, Yamata-no-Orochi, Kikuri-Hime, Kushinada-Hime, Sukuna-Hikona, Susano-o, Yomotsu-Shikome, Yamato-Takeru, Kin-Ki / Sui-Ki / Fuu-Ki / Ongyo-Ki, Tan-Ki, Mou-Ryo. Many others are solid (Okuninushi, Sarutahiko, Kotoshironushi, Hitokotonushi, Omoikane, Hinokagutsuchi, Arahabaki, Amaterasu, Tsukuyomi, Yatagarasu). There is no mechanical rule; look each name up.
4. **Long vowels are handled inconsistently**: dropped in Okuninushi, Oyamatsumi, Shuten Doji, Ibaraki Doji, Raiju, Seiryu, Neko Shogun; written out as ou/uu in Koumokuten, Zouchouten, Daisoujou, Fudou Myouou, Oumononushi, Fuu-Ki, Raijuu. Follow the attested spelling per demon; for an unattested Japanese name either style has precedent, with the dropped form more common in the newest games (Oyamatsumi, Okuninushi).
5. **Sanskrit/Kunrei-style "s" has been migrating to "sh"**: Yaksini -> Yakshini, Laksmi -> Lakshmi, Kusi Mitama -> Kushi Mitama, Hitokotonusi -> Hitokotonushi. Pisaca and Marici remain in the older style.
6. **Generic or pun names are translated, not romanised**: ガキ = Preta, ヘルズエンジェル = Hell Biker, ジャアクフロスト = Black Frost, ジャックランタン = Jack-o'-Lantern (formerly Pyro Jack), レディーゾンビ = Zombie Lady, しょけいライダー = Death Rider, はかいそう = Fallen Monk. Japanese portmanteau jokes are romanised (Bodyconian, Obattarion).
7. **"Most recent" is not a single game**: SMT V lacks many 1990s demons, so the practical order of precedence is SMT V / Vengeance and Raidou Remastered, then Nocturne HD, then SMT IV / IV Apocalypse and Soul Hackers 3DS, then SMT1 for demons that appear nowhere later (e.g. Oumononushi, Souyou, Tun Kou, Shanhui, the human enemy types).

RECOLLECTION, unverified: パスカル = Pascal (SMT I's dog; not in any dataset checked), 平将門 written in full as "Taira no Masakado" in prose, YHVH as the spelling of the SMT II / SMT IV Apocalypse deity, and セト as "Seth" in every release (the compendium has only "Seth"; "Set" was not found).

### Gaps
- Giten's own roster was not available to me, so demons unique to it (or to the tabletop RPG) may have no official English at all; they would need case-by-case romanisation under rules 1-6.
- The PS2-era Nocturne spellings (Mikazuchi, Bishamon, Koumoku, Zouchou, Houou, Kau, Ongyo-ki) appear in the compendium without a game attribution; I could not confirm which release each belongs to.
- No Atlus West staff statement of an explicit demon-spelling style guide was found; the rules above are inferred from the name data.
- Udon's English Shin Megami Tensei / Kaneko art books were not consulted (no accessible text); they may give official spellings for 1990s-only demons.

## 7. Official or semi-official English for this game and its tabletop source

### Takeaway
No Atlus or Atlus West English rendering of 偽典・女神転生 東京黙示録 or of the 真・女神転生RPG tabletop books was found; the only official English precedent for the subtitle is Manga Entertainment's release of the related OVA 真・女神転生 東京黙示録 as "Tokyo Revelation". Everything else in English about this game is database or fan-wiki usage.

### Cited Findings
- The game was published by ASCII (not Atlus) for PC-9801/9821 on 4 April 1997 and for Windows 95/98 on 22 December 1999; game design/direction by 鈴木一也, story plot by 健部伸明, scenario by 日下朝人, character design by 相崎勝美, original character design by 金子一馬, sound by 増子司 — [ja.wikipedia, 偽典・女神転生 東京黙示録](https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録)
- Its rules (awakening conditions, ally-demon growth, skill families) are taken almost unchanged from the tabletop 真・女神転生RPG 基本システム by 鈴木一也, and it fills in parts of the unfinished manga 真・女神転生 東京黙示録 (story 鈴木一也, art 御祇島千明) — [ja.wikipedia, 偽典・女神転生 東京黙示録](https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録)
- Japanese system terms attested for the game (English deliberately not taken from any Giten-specific wiki text): 仲魔, 悪魔合体, 邪教の館, 会話, 覚醒イベント, スキル, 直感, 精神力, 加護, 知恵, デビルバスター, 初台シェルター, 原宿シェルター, 御田急ハルク, 金剛神界; characters 葛城史人 (protagonist; 相馬雪彦 in development/novel), 橘由宇香 (内海笙子 in development/novel), 飛鳥泪, 早坂達也, 桐島英美, 西野義雄, 山瀬勇, 園田哲也, 上河公輝, 山田カズミ, 相馬三四郎 — [ja.wikipedia, 偽典・女神転生 東京黙示録](https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録)
- English-language game databases list the game under its romanised title only, "Giten Megami Tensei: Tokyo Mokushiroku" (MobyGames also records the nickname "Gigaten") — [MobyGames](https://www.mobygames.com/game/24904/giten-megami-tensei-tokyo-mokushiroku/), [Giant Bomb](https://www.giantbomb.com/games/3030-4746/)
- megatenwiki titles its article "Giten Megami Tensei: Tokyo Revelation" and glosses the Japanese title as "Pseudepigrapha Goddess Reincarnation: Tokyo Revelation"; it states the game has had no official release outside Japan — [megatenwiki, Giten Megami Tensei: Tokyo Revelation](https://megatenwiki.com/wiki/Giten_Megami_Tensei:_Tokyo_Revelation) (snippet). This is a FAN/wiki title convention, not an Atlus string.
- The related two-episode OVA 真・女神転生 東京黙示録 (1995, J.C.Staff) was licensed by Manga Entertainment and released in English as **Tokyo Revelation** (US VHS 1997, DVD 27 August 2002) — [Anime News Network encyclopedia](https://www.animenewsnetwork.com/encyclopedia/anime.php?id=763), [MyAnimeList](https://myanimelist.net/anime/1338/Shin_Megami_Tensei__Tokyo_Mokushiroku)
- A novelisation exists: 偽典・女神転生 遠く流されて〜EXILE〜 (健部伸明, 成田美弥子) — [ja.wikipedia, 偽典・女神転生 東京黙示録](https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録)
- A fandom-wiki summary says the Gaeans appear in "Shin Megami Tensei: Tokyo Revelation" as the "Cult of Gaia"; the context (OVA dub, manga, or wiki paraphrase) is unclear, so this is not usable as an official term — [fandom, Ring of Gaea](https://megamitensei.fandom.com/wiki/Ring_of_Gaea) (snippet)

### Inferences
- "Tokyo Revelation" is the only English form of 東京黙示録 with an official licensee behind it (the OVA), which makes it the defensible English subtitle; "Tokyo Apocalypse" was not found in any official or database source. "Giten" has no official English; "Pseudepigrapha" is megatenwiki's literal gloss.
- Because the publisher was ASCII and no localisation exists, every Giten-specific proper noun (characters, shelters, organisations, awakening/skill names from the tabletop rules) has to be an original translation; only the shared Megami Tensei vocabulary in sections 1-6 has an official baseline.
- デビルバスター is also the Japanese term in the SMT II setting; its plain transliteration is "Devil Buster" (megatenwiki's Cathedral of Shadows page uses that phrase, snippet), but I found no official English game string for it. Treat as unverified.

### Gaps
- I did not find any Atlus, Atlus West, Sega or ASCII English-language document (press release, art book, anniversary site) that names this game or the 真・女神転生RPG 基本システム / 覚醒篇 rulebooks; absence in my searches is not proof none exists.
- The Japanese atwiki pages for 偽典・女神転生 and the tabletop rulebook term lists (races, skills, items as used in Giten itself) were not located; the game's actual race, skill and item lists therefore still need to be matched against the tables above.
- By instruction, the existing fan translation patch, its readme, screenshots and videos were not opened, and megatenwiki's Giten article body (which may reflect that patch) was not used for any English term; only its title and the "no official release" statement are recorded.
- Whether the Manga Entertainment dub of the OVA contains usable English forms of shared terms (e.g. its rendering of ガイア教) was not checked.
