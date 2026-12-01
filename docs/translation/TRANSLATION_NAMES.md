# Translation Name Index

The single source of truth for every name and term in the English translation of 偽典・女神転生 東京黙示録. The rules it follows are in `TRANSLATION_STYLE_GUIDE.md`; the file formats and the Japanese dump are described in `TRANSLATION_MERGE_NOTES.md`.

## Rules
- **Every name in the translation comes from this index.** A name that is not here is added here first, as `provisional` if unsure, and only then used.
- **Never rename silently.** To change a name: change its row, add a row to the change log at the end of this file (date, ID, old, new, why), then fix every use, found by searching the Japanese term in the dump, not the old English.
- **`provisional`** in the notes marks an entry that is unsure: an unverified reading, a name whose origin is not identified, or a choice the owner should confirm. Everything else is decided.
- **Atlus** in the notes means the English is the one an official Atlus game uses for the same Japanese. Where official games disagree, the newest form is used and the note says so (style guide, section 6).
- **Hepburn column:** modified Hepburn with macrons, derived from the reading; it is the reference form. **English column:** what the game shows. The game's half-width font has no macrons, so the English never has them (style guide, section 7).
- **`fit: N > M cells`** in the notes means the English is longer than M half-width cells: the narrowest column the program prints that table in, where it is known (style guide 8: skills 18 and items 22, printed whole in the English ROM since D148; objects 16, races 10, demon classes 11, titles 14, areas and districts 20), and otherwise the longest Japanese name of the table. A note that starts `fit:` without numbers gives the short form already chosen for that column, and the long form it replaces.
- Japanese names are given as the data writes them, slips included; a slip that the English corrects is noted in the row and logged in `CONTENT_PARITY_MANIFEST.md`.

## IDs
| Prefix | What it is | Where the Japanese is |
|---|---|---|
| `N:kind:index` | A row of the extractor's `names.tsv` (same ID) | data tables on the disc |
| `CH:` | Character | script (speaker tags), `src/Game/character.c` |
| `SP:` | Speaker tag of an unnamed person | script |
| `FA:` | Faction, rank or title | script |
| `T:` | Term of the setting or the system | script, program strings, pictures |
| `ST:` | Stat or battle value | program strings |
| `CD:` | Condition | program strings |

The tables joined with the dump (`N:` rows) are built from the translator's one-line-per-name data by `translation/work/build_names.py`, which also writes `translation/en/names.tsv` for the re-inserter. After a change the row here is edited first.

## Not yet in the index
- Speaker tags and names that occur only inside script files that are not translated yet (the dump has about 600 distinct speaker tags, many of them one-scene). They are added as each file is translated.
- How each speaker addresses the hero and the heroine: their names are printed by an opcode the dump does not show yet (`TRANSLATION_MERGE_NOTES.md`, operand table).


## Title and world

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| T:title | term | 偽典・女神転生 東京黙示録 | ぎてん めがみてんせい とうきょうもくしろく | Giten Megamitensei Tōkyōmokushiroku | Giten Megami Tensei: Tokyo Mokushiroku | — | — | The title stays romanised: no official English exists. 偽典 is "apocrypha"; 東京黙示録 was released in English as "Tokyo Revelation" for the related 1995 OVA only. The logo is a picture (parity manifest) | title pictures 02203, 02513 | 2026-11-23 |
| T:daihakai | term | 大破壊 | だいはかい | Daihakai | the Great Cataclysm | — | — | Atlus (SMT I, 2014). The nuclear strike on Tokyo | script | 2026-11-23 |
| T:mashinsai | term | 魔震災 | ましんさい | Mashinsai | the Demonquake | — | — | provisional. The great earthquake that followed the strike; reading unverified | public sources | 2026-11-23 |
| T:kongo | place | 金剛神界 | こんごうしんかい | Kongōshinkai | the Diamond Realm | — | — | provisional. Atlus form as recalled (SMT IV Apocalypse); to check against an official script | public sources | 2026-11-23 |
| T:shelter | term | シェルター | シェルター | Sherutā | Shelter | — | — | capital when part of a name (Hatsudai Shelter), lower case otherwise | script | 2026-11-23 |
| T:terminal | term | アームターミナル | アームターミナル | Āmutāminaru | Arm Terminal | — | — | the arm-worn computer; the script writes ＣＯＭＰ in one scene (ms0015 0:8), translated "COMP" there; Arm Terminal everywhere else | script | 2026-11-23 |
| T:akuma | term | 悪魔 | あくま | Akuma | demon | — | — | Atlus. "Devil" only in fixed names (Devil Buster, DDS) and the race Devil | script | 2026-11-23 |
| T:nakama | term | 仲魔 | なかま | Nakama | ally; allied demon | — | — | Atlus uses plain words, not a coinage. Menus: "Allies". 仲魔になる is "join you" | code.tsv, script | 2026-11-23 |
| T:akumajin | term | 悪魔人 | あくまじん | Akumajin | half-demon | — | — | provisional. People part human, part demon. Reading unverified | script (speaker tag) | 2026-11-23 |
| T:mutant | term | ミュータント | ミュータント | Myūtanto | mutant | — | — | also a speaker tag: Mutant. The mutants of Ariake, who serve Hiruko, speak politely and gravely, with no contractions (ms0012) | script | 2026-11-23 |
| T:demihuman | term | デミ・ヒューマン | デミ・ヒューマン | Demi Hyūman | demi-human | — | — | artificial humans; デミノイド / デミ・ノイド is "Deminoid", kept apart from the race Demonoid | public sources | 2026-11-23 |
| T:magnetite | term | マグネタイト | マグネタイト | Magunetaito | Magnetite | — | — | Atlus. 生体マグネタイト is "living Magnetite" | script | 2026-11-23 |
| T:mag | term | ＭＡＧ | ＭＡＧ | ＭＡＧ | MAG | — | — | Atlus. The unit shown after amounts | code.tsv | 2026-11-23 |
| T:gem | term | 宝石 | ほうせき | Hōseki | Gem | — | — | an offering in demon conversation (ms6000); provisional; also asked for by name in ms6001 | script | 2026-11-23 |
| T:magicstone | term | 魔石 | ませき | Maseki | magic stone | — | — | the demons' own word for the item Life Stone (N:item:34): lower case, in demon speech only; the hero's menus and the item say Life Stone (owner, 2026-11-25) | script | 2026-11-23 |
| T:jewel | term | 宝玉 | ほうぎょく | Hōgyoku | Jewel | — | — | an offering in demon conversation, beside 宝石 Gem (ms6001); provisional | script | 2026-11-23 |
| T:megatonpunch | term | メガトンパンチ | メガトンパンチ | Megatonpanchi | Megaton Punch | — | — | Emi's jealous punch when a demon flirts with the hero; Rui's is 鉄拳, "iron fist" (ms6004); a demon throws one at the hero too (ms6101 8:1) | script | 2026-11-23 |
| T:loki | term | ロキ | ろき | Roki | Loki | — | — | the Norse trickster god, named only by a childish demon that wants to be fused into something cool (ms600b 11:2); not a demon of this game | script | 2026-11-23 |
| T:snack-candynandy | term | キャンディーナンディー | きゃんでぃーなんでぃー | Kyandīnandī | Candy Nandy | — | — | provisional; a snack an undead demon gives the hero ("It isn't meat, but..."; block 14, entry 115 of ms6013 to ms6016); a pun on Nandi (ナンディ), the sacred bull, who is not a demon of this game | script | 2026-11-23 |
| T:snack-angeltea | term | エンジェルティー | えんじぇるてぃー | Enjerutī | Angel Tea | — | — | a snack an undead demon gives the hero ("It isn't meat, but..."; block 14, entry 116 of ms6013 to ms6016); after Angel (N:object:p2067) | script | 2026-11-23 |
| T:snack-kikimoramilk | term | キキーモラミルク | ききーもらみるく | Kikīmoramiruku | Kikimora Milk | — | — | a snack an undead demon gives the hero ("It isn't meat, but..."; block 14, entry 117 of ms6013 to ms6016); after Kikimora, the Slavic house spirit (Atlus spelling), not a demon of this game | script | 2026-11-23 |
| T:snack-browniecookies | term | ブラウニークッキー | ぶらうにーくっきー | Buraunīkukkī | Brownie Cookies | — | — | a snack an undead demon gives the hero ("It isn't meat, but..."; block 14, entry 118 of ms6013 to ms6016); after Brownie (N:object:p20ec); the item チョコブラウニー is Choco Brownie (N:item:21) | script | 2026-11-23 |
| T:snack-legiongummies | term | レギオングミ | れぎおんぐみ | Regiongumi | Legion Gummies | — | — | a snack an undead demon gives the hero ("It isn't meat, but..."; block 14, entry 119 of ms6013 to ms6016); after Legion (N:object:p2122) | script | 2026-11-23 |
| T:snack-turdakcalcium | term | トゥルダクカルシウム | とぅるだくかるしうむ | Turudakukarushiumu | Turdak Calcium | — | — | a snack an undead demon gives the hero ("It isn't meat, but..."; block 14, entry 120 of ms6013 to ms6016); after Turdak (Atlus spelling), not a demon of this game | script | 2026-11-23 |
| T:snack-anzuraisins | term | アンズーレーズン | あんずーれーずん | Anzūrēzun | Anzu Raisins | — | — | a snack a ghost carries ("[name] had some Shelter-made..."; ms610b block 15, entry 118); after Anzu (Atlus spelling), not a demon of this game | script | 2026-11-23 |
| T:snack-barongmarrons | term | バロンマロン | ばろんまろん | Baronmaron | Barong Marrons | — | — | provisional; a snack a ghost carries ("[name] had some Shelter-made..."; ms610b block 15, entry 119); a pun on Barong (N:object:p2050) and marron, chestnut | script | 2026-11-23 |
| T:snack-knockercola | term | ノッカーコーク | のっかーこーく | Nokkākōku | Knocker Cola | — | — | a snack a ghost carries ("[name] had some Shelter-made..."; ms610b block 15, entry 120); after Knocker (N:object:p20eb); コーク is cola, not the brand | script | 2026-11-23 |
| T:snack-omoikanebread | term | オモイカネパン | おもいかねぱん | Omoikanepan | Omoikane Bread | — | — | a snack a ghost carries ("[name] had some Shelter-made..."; ms610b block 15, entry 121); after Omoikane (Atlus spelling), not a demon of this game | script | 2026-11-23 |
| T:snack-audreyhoney | term | オードリーハニー | おーどりーはにー | Ōdorīhanī | Audrey Honey | — | — | a snack a ghost carries ("[name] had some Shelter-made..."; ms610b block 15, entry 122); after Audrey (Atlus spelling), not a demon of this game | script | 2026-11-23 |
| T:snack-shivaliver | term | シヴァレバー | しゔぁればー | Shivarebā | Shiva Liver | — | — | a snack a ghost carries ("[name] had some Shelter-made..."; ms610b block 15, entry 123); after Shiva (Atlus spelling), not a demon of this game | script | 2026-11-23 |
| T:tekelili | term | てけり・てけりりりり | てけり・てけりりりり | Tekeri Tekeriririri | Tekeli-li | — | — | the slimes' cry (ms610c block 14, entry 0: "Tekeli-li, tekeli-li-li-li......"); the shoggoths' cry of Poe and Lovecraft, in its usual English spelling | script | 2026-11-23 |
| T:frostko | term | フロスト子 | ふろすとこ | Furosutoko | Frost-ko | — | — | provisional; Jack Frost's ice-cream and snowman talk (et/ scripts id00c2 and id00c3, block 0, entry 0); a girl's name made from Frost with the ending -ko, given to the snowman you build ("Frost-ko-chan") | script | 2026-11-23 |
| T:haagengutz | term | ハーゲンガッツ | はーげんがっつ | Hāgengattsu | Haagen-Gutz | — | — | provisional; Jack Frost's ice-cream and snowman talk (et/ scripts id00c2 and id00c3, block 0, entry 0); a pun on a premium ice-cream brand (ガッツ, guts); the hero has a value pack | script | 2026-11-23 |
| T:baribarikun | term | バリバリ君 | ばりばりくん | Baribarikun | Bari-Bari-kun | — | — | provisional; Jack Frost's ice-cream and snowman talk (et/ scripts id00c2 and id00c3, block 0, entry 0); a pun on a well-known ice pop; written "a Bari-Bari-kun ice pop" so the reader knows what it is | script | 2026-11-23 |
| T:macca | term | マッカ | マッカ | Makka | Macca | — | — | Atlus. Currency; written after the number: "500 Macca" | code.tsv | 2026-11-23 |
| T:gattai | term | 悪魔合体 | あくまがったい | Akumagattai | demon fusion | — | — | Atlus. 二身合体 two-demon fusion, 三身合体 triple fusion | public sources | 2026-11-23 |
| T:jakyo | place | 邪教の館 | じゃきょうのやかた | Jakyōnoyakata | Cathedral of Shadows | — | — | Atlus | et0101 | 2026-11-23 |
| T:yakata-no-aruji | character | 館の主 | やかたのあるじ | Yakatanoaruji | Master of the Cathedral | addresses the party as 汝 | 我 / 汝; archaic and lofty: no contractions, formal diction | speaker tag | script | 2026-11-23 |
| T:getsurei | term | 月齢 | げつれい | Getsurei | moon phase | — | — | Atlus. 新月 New Moon, 満月 Full Moon, 半月 Half Moon; the counter ／28 stays a number. In sentences 満月 is "the full moon", 満月の日 "the day of the full moon", 満月が過ぎるまで "until the full moon has passed" | code.tsv | 2026-11-23 |
| T:zokusei | term | 属性 | ぞくせい | Zokusei | alignment | — | — | Atlus. When it means an attack type: "attribute". The exam in ms0017 writes the alignment words in capitals, and they stay so: LIGHT, NORMAL, DARK; LAW, NEUTRAL, CHAOS (its ＮＯＭＡＬ is a slip: parity manifest) | code.tsv, script | 2026-11-23 |
| T:law | term | ロウ / Ｌ | ロウ / Ｌ | Rou / Ｌ | Law | — | — | Atlus. Axis letters L / N / C stay as drawn | bitmap 0508, code.tsv | 2026-11-23 |
| T:chaos | term | カオス / Ｃ | カオス / Ｃ | Kaosu / Ｃ | Chaos | — | — | Atlus | bitmap 0508 | 2026-11-23 |
| T:neutral | term | ニュートラル / Ｎ | ニュートラル / Ｎ | Nyūtoraru / Ｎ | Neutral | — | — | Atlus | bitmap 0508 | 2026-11-23 |
| T:light | term | ライト / Ｌ | ライト / Ｌ | Raito / Ｌ | Light | — | — | Atlus | bitmap 0508 | 2026-11-23 |
| T:dark | term | ダーク / Ｄ | ダーク / Ｄ | Dāku / Ｄ | Dark | — | — | Atlus | bitmap 0508 | 2026-11-23 |
| T:shuzoku | term | 種族 | しゅぞく | Shuzoku | race | — | — | Atlus. Drawn into bitmaps 0505, 0506, 0511 (parity manifest) | bitmaps | 2026-11-23 |
| T:kakusei | term | 覚醒 | かくせい | Kakusei | awakening | — | — | gaining a new ability track at story events; the messages are "awakened to computer skill", "hand-to-hand skill", "firearms skill" and, for 魔道, "sorcery", worded like the combat types of the exam notices (ms002a); as a change of form the messages are "awakened and became an angel", "a four-armed Deity" (魔神) and "a Kishin" (鬼神), with the race names of the tables (ms002c) | public sources | 2026-11-23 |
| T:dds | term | ＤＤＳ | ＤＤＳ | ＤＤＳ | DDS | — | — | Digital Devil Summoner (デジタル・デビル・サマナー), the summoning program; a demon it saves is a Digital Devil (デジタル・デビル) (ms001e). Written Ｄ.Ｄ.Ｓ once, in ms0022: still DDS. See T:ddc | code.tsv, item 123 | 2026-11-23 |
| T:dcs | term | ＤＣＳ | ＤＣＳ | ＤＣＳ | DCS | — | — | Devil Communication System (the credits picture writes "Devil Communication Systems") | code.tsv | 2026-11-23 |
| T:das | term | ＤＡＳ | ＤＡＳ | ＤＡＳ | DAS | — | — | Devil Analyze System | code.tsv | 2026-11-23 |
| T:ans | term | ＡＮＳ | ＡＮＳ | ＡＮＳ | ANS | — | — | Auto Navigation System | item 126 | 2026-11-23 |
| T:ams | term | ＡＭＳ | ＡＭＳ | ＡＭＳ | AMS | — | — | Auto Mapping System; the DB Hotline spells it A.M.S. [Auto Map Scanner] (ms006a); the map terminals say ＡＭＳ用マップデータ: "AMS map data" (ms00a0 to ms00ae) | code.tsv | 2026-11-23 |
| T:ddm | term | Ｄ.Ｄ.Ｍ. | Ｄ.Ｄ.Ｍ. | Ｄ.Ｄ.Ｍ. | D.D.M. | — | — | Digital Devil Mail (デジタル・デビル・メイル, spelled out in ms0022 and, word by word, in ms0027; twice in ms0027 the last period is missing): the program by which demons are sent into a shelter as data. Written with dots as the script does (15 uses; never ＤＤＭ). No article: "through D.D.M." | script | 2026-11-23 |
| T:farm | term | ファーム | ファーム | Fāmu | the Farm | — | — | the biotechnology plant inside Hatsudai Shelter; capital F, with "the" | script | 2026-11-23 |
| T:companion | term | コンパニオンアニマル | コンパニオンアニマル | Konpanion'animaru | companion animal | — | — | lower case. 戦闘用コンパニオンアニマル is "combat companion animal" (CH:newton) | script | 2026-11-23 |
| T:zensen-kichi | term | 前線基地 | ぜんせんきち | Zensenkichi | forward base | — | — | Pentagramma's base (ペンタグランマ前線基地: "Pentagramma's forward base"). Lower case in sentences, capitals on a sign | script | 2026-11-23 |
| T:kakuheki | term | 隔壁 | かくへき | Kakuheki | bulkhead | — | — | the thick iron-and-lead door that seals off part of a shelter; 隔壁の扉 is "bulkhead door" | script | 2026-11-23 |
| T:tsushinki | term | 通信機 | つうしんき | Tsūshinki | radio | — | — | 通信をする is "use the radio"; 通信 between rooms of the shelter is "a call", 留守録モード "recording mode" (ms000c) | script | 2026-11-23 |
| T:lab | term | ラボ | ラボ | Rabo | the Lab | — | — | the shelter's research section; capital L, with "the" | script | 2026-11-23 |
| T:keypad | term | 入力板 | にゅうりょくばん | Nyūryokuban | keypad | — | — | ＩＤ入力板 is "ID keypad"; its picture is in the parity manifest | script | 2026-11-23 |
| T:tsumesho | term | 詰め所 | つめしょ | Tsumesho | squad room | — | — | the Devil Busters' room on B5F; the script also writes 詰所 (ms000c); Pentagramma's own 詰所 in the Resistance base is "squad room" too: the narration compares the two rooms (ms005b); the Baal soldiers' 詰所 in the labor camp is "guardroom" (ms005c); the 詰所 on B1F of the Tocho, where Watanabe has the hero and Sonoda locked up, is "the B1F squad room" (ms005d) | script | 2026-11-23 |
| T:iryo | term | 医療施設 | いりょうしせつ | Iryōshisetsu | medical facility | — | — | the shelter's hospital section | script | 2026-11-23 |
| T:analyze | term | デビルアナライズ | デビルアナライズ | Debiruanaraizu | Devil Analyze | — | — | Atlus (Devil Analyze System, T:das). Short form アナライズ: "the Analyze". Menus use plain words: "analysis" (code.tsv) | script | 2026-11-23 |
| T:tokurei | term | 特例合格 | とくれいごうかく | Tokureigōkaku | pass by special exception | — | — | the hero is a trainee: joining the Devil Busters outside the usual exam; it is how the hero joins after failing (ms001e). 戦闘員 is "combatant", 教官 "instructor", 配属 "assigned" | script | 2026-11-23 |
| T:hoju | term | 宝珠 | ほうじゅ | Hōju | orb | — | — | the unnamed orb said to raise even the dead (ms0002; Sanshiro carries one in ms0020): "the orb", lower case. Named items keep their own rows (龍宝珠: Dragon Jewel) | script | 2026-11-23 |
| T:adam | term | ADAM-23 | ADAM23 | ADAM-23 | ADAM-23 | — | — | the shelter's information system; on screen Shelter-Server "ADAM-23": the shelter network reached by radio, with mail to the shelter centers (センター: Center), e-mail, information posts, the DB Hotline (DBホットライン) for Devil Busters, and the Network Room <grid> (ネットワークルーム＜grid＞) forums, see T:neophilic (ms006a) | public sources | 2026-11-23 |
| T:neophilic | term | ネオフィリック | ネオフィリック | Neofirikku | Neophilic | — | — | a forum of the Network Room <grid> on ADAM-23, under Lifestyle (ライフスタイル); 前時代文化 is the closed forum Old-Era Culture. Its posters go by handles: きつね Kitsune (a Devil Buster of Ochanomizu), ＮＯＲＡ NORA, 乱歩 Ranpo, サスケ Sasuke, Ｌuca Luca, ナルヤ Naruya (of Harajuku). （笑） is "(laughs)", （苦笑） "(wry grin)"; emoticons are kept (ms006a); Kitsune signs a mail to the hero 雨宮きつね: Amamiya Kitsune (reading of 雨宮 assumed), polite (です), and calls him family name + 君: -kun (ms006b) | script | 2026-11-23 |
| T:vr | term | バーチャルトレーナー | バーチャルトレーナー | Bācharutorēnā | Virtual Trainer | — | — | the VR training room; the script also writes ヴァーチャトレーナー and ヴァーチャルトレーナー (ms000c, ms0016; parity manifest); its dungeon is the Virtual Dungeon. Its levels stay in capitals: HIGH, MIDDLE, LOW (ＨＩ is HI). Its computer voice, written in katakana with spaces, is translated as plain, terse sentences with no contractions (ms0016) | public sources | 2026-11-23 |
| T:class | term | 市民階級 | しみんかいきゅう | Shiminkaikyū | citizen class | — | — | スペシャルＡ is "Special A", Ｃランク is "Rank C", Ｄランク "Rank D"; Ｂ以下 "class B or below"; 階級差 "the gap in class"; 階級制度 "class system" (ms001d); 市民ランク is also "citizen class" (ms0023) | public sources | 2026-11-23 |
| T:seiou | term | 聖王 | せいおう | Seiō | Holy King | — | — | title of Kazusa in the Ishtar sects; also in item and skill names. Reading unverified. The Shibuya investigators use it for the sacred king of the old goddess cults, killed after his term (ms0006) | public sources, et0001 | 2026-11-23 |
| T:taikagaku | item | 対化学戦スーツ | たいかがくせんスーツ | Taikagakusensūtsu | chemical warfare suit | — | — | story item; item name N:item:432; スーツ室 is "the suit room", 小型対化学戦スーツ室 "the small chemical warfare suit room" (ms0056) | script | 2026-11-23 |
| T:regalia | term | 三種の神器 | さんしゅのじんぎ | Sanshunojingi | the Three Sacred Treasures | — | — | the Kusanagi Sword, the Yata Mirror, the Yasakani Magatama; 八咫の鏡 in the script is the item 八咫鏡, "the Yata Mirror", found in Maitreya's chamber (ms0024) | public sources | 2026-11-23 |
| T:goshiki | place | 五色不動 | ごしきふどう | Goshikifudō | the Goshiki Fudo | — | — | the five Fudo temples of Tokyo (areas m0049 to m004d) | public sources | 2026-11-23 |
| T:seijo | faction | 聖城学園 | せいじょうがくえん | Seijōgakuen | Seijo Academy | — | — | the school whose students became demons. Reading unverified | public sources | 2026-11-23 |
| T:initiation | term | イニシエーション | イニシエーション | Inishiēshon | the Initiation | — | — | Bael's rite, which Adonis grants to captives who work hard; it frees them from labor. Capital I, with "the"; イニシエーションの儀式 is "the rite of Initiation"; イニシエーションの間 is "the chamber of Initiation"; Adonis gives a fluorescent green drink (ms006c) | script | 2026-11-23 |
| T:banzai | term | 万歳 | ばんざい | Banzai | hail | — | — | provisional. The cheer for Bael that the laborers must give before they are fed: バエル様万歳 is "Hail Bael-sama!", 万歳する is "hail Bael". Not left as "banzai"; other uses of the word are decided where they occur | script | 2026-11-23 |
| T:ancientmirror | term | 古代の鏡 | こだいのかがみ | Kodainokagami | the ancient mirror | — | — | what the laborers of the Yoyogi Labor Camp dig for: whoever finds it, they are told, will be released (ms006d) | script | 2026-11-23 |
| T:laborer | term | 労働者 | ろうどうしゃ | Rōdōsha | laborer | — | — | the captives who work in Bael's castle; the Baal Soldiers also call them 奴隷, "slaves" | script | 2026-11-23 |
| T:runaway | term | 脱走者 | だっそうしゃ | Dassōsha | runaway | — | — | what the Baal Soldiers call captives who escape | script | 2026-11-23 |
| T:torturechamber | place | 拷問室 | ごうもんしつ | Gōmonshitsu | torture chamber | — | — | a room under Bael's castle | script | 2026-11-23 |
| T:messhall | place | 食堂 | しょくどう | Shokudō | mess hall | — | — | the laborers' dining room under Bael's castle; 食堂 elsewhere is decided where it occurs | script | 2026-11-23 |
| T:armory | place | 武器庫 | ぶきこ | Bukiko | armory | — | — | a room under Bael's castle | script | 2026-11-23 |
| T:coliseum | term | 地下コロシアム | ちかコロシアム | Chikakoroshiamu | underground coliseum | — | — | the demons' arena under Shinjuku Ground Zero; 新宿爆心地コロシアム is "the Shinjuku Ground Zero coliseum", 爆心地 alone "Ground Zero". "Coliseum" as in Rinkai Coliseum (N:area:m0056) | script | 2026-11-23 |
| T:magicbox | term | 魔法の箱 | まほうのはこ | Mahōnohako | magic box | — | — | a box said to yield one jewel at each full moon (a rumor in ms0004 and ms0026); a half-demon woman of the Shinagawa hotel wears one of its jewels (ms0069) | script | 2026-11-23 |
| T:yomi | term | 黄泉の世界 | よみのせかい | Yominosekai | the land of Yomi | — | — | the world of the dead; compare Yomotsu Hirasaka (N:area:m000c) | script | 2026-11-23 |
| T:hiyaku | term | 秘薬 | ひやく | Hiyaku | secret elixir | — | — | Adonis's healing liquid, in a small vial (ms0005), and the Kunitsukami's healing elixir at Ariake (ms0012); the drug that makes his household obey is 薬, "the drug" | script | 2026-11-23 |
| T:gosho | term | 御所 | ごしょ | Gosho | residence | — | — | what Adonis's household calls his shelter: "the residence of the great Adonis-sama" | script | 2026-11-23 |
| T:itemlines | term | を入手した / をあきらめた | — | — | Obtained X. / Gave up X. | — | — | the two lines of every item pickup in the script; the item name is used as it stands in the index, with no article | script | 2026-11-23 |
| T:kekkai | term | 結界 | けっかい | Kekkai | barrier | — | — | the wards over Shibuya, Bael's Castle and Tokyo; 聖なる結界 is "holy barrier"; the shelters' 結界システム is "barrier system" (ms001d) | script | 2026-11-23 |
| T:bunrei | term | 分霊 | ぶんれい | Bunrei | soul fragment | — | — | provisional. A part of a god's or demon lord's soul, reborn as a separate being (Adonis and Baal Hadad for Bael; the heroine for Ishtar; Nishino for Marduk). No Atlus English found | script | 2026-11-23 |
| T:messiah | term | メシア | メシア | Meshia | Messiah | — | — | 救世主 is "savior"; メシア教会 is the Messian Church (FA:messian) | script | 2026-11-23 |
| T:maou | term | 魔王 | まおう | Maō | demon lord | — | — | in a sentence; the race label 魔王 stays Tyrant (N:race:50) | script | 2026-11-23 |
| T:seichi | term | 聖地 | せいち | Seichi | holy land | — | — | Shibuya under the barrier: "the holy land of Shibuya" (the Japanese puts 渋谷 in ＜ ＞, dropped as highlighting); 選ばれし者 is "the chosen" | script | 2026-11-23 |
| T:father | term | 全能なる父 | ぜんのうなるちち | Zennōnaruchichi | the Almighty Father | — | — | Gabriel's name for God; 主 is "the Lord", 神 "God" | script | 2026-11-23 |
| T:dagon | term | ダゴン | ダゴン | Dagon | Dagon | — | — | the fish-shaped god, father of Baal (an investigator's report, ms0006) | script | 2026-11-23 |
| T:biotank | term | 培養槽 | ばいようそう | Baiyōsō | bio-tank | — | — | Kusaka's tanks that keep body parts alive; the item 個人用培養槽 is Personal Bio-Tank (N:item:186); Cyphre's laboratory in Kanda sells one: 個人用培養槽 "a personal bio-tank" in his words, carried by a demon with high Vitality (ms0065) | script | 2026-11-23 |
| T:parts | term | パーツ | パーツ | Pātsu | parts | — | — | the heroine's body parts: 左腕 left arm, 右腕 right arm, 左脚 left leg, 右脚 right leg, 胸部 chest, 腹部 abdomen, 頭部 head. a part 分離された from a beaten demon "came away"; 再生 of a part is "regenerate"; 復活 of a person is "revive" or "bring back" | script | 2026-11-23 |
| T:shoukaijou | term | 紹介状 | しょうかいじょう | Shōkaijō | letter of introduction | — | — | Dr. Hirasawa's letter to Kusaka | script | 2026-11-23 |
| T:clinicrooms | term | 診療室 / 治療室 / 診察室 / 手術室 | — | — | treatment room / treatment room / examination room / operating room | — | — | the rooms of Kusaka's clinic (ms0007) | script | 2026-11-23 |
| T:corpsecollector | term | 死体回収業者 | したいかいしゅうぎょうしゃ | Shitaikaishūgyōsha | corpse collectors | — | — | they sell bodies to Kusaka; 業者 alone: "the dealers". Dr. Yamamoto sold them bodies from Millennium General Hospital; the buyers are mostly the laboratory in Ichigaya (ms0066) | script | 2026-11-23 |
| T:cybernetic | term | サイバネティック医療 | — | — | cybernetic medicine | — | — | the script writes サイバネック (parity manifest); サイバーアーム is "Cyber Arm" | script | 2026-11-23 |
| T:graftpet | term | 癒着ペット | ゆちゃくペット | Yuchakupetto | graft pet | — | — | provisional. An artificial creature implanted in the body, a Roppongi fashion | script | 2026-11-23 |
| T:organicdemi | term | 有機デミ・ヒューマン | ゆうきデミ・ヒューマン | Yūkidemi Hyūman | organic demi-human | — | — | Kusaka's nurses: artificial life with DNA of its own; see T:demihuman | script | 2026-11-23 |
| T:resurrection | term | 復活の儀式 | ふっかつのぎしき | Fukkatsunogishiki | rite of resurrection | — | — | calls the soul back; Kusaka's method revives the body alone | script | 2026-11-23 |
| T:kanrakugai | term | 歓楽街 | かんらくがい | Kanrakugai | pleasure quarter | — | — | Roppongi's; 大歓楽街 is the Grand Pleasure Quarter (N:area:m002d); キャンプ内の歓楽街 is "the camp's pleasure quarter" (ms005c) | script | 2026-11-23 |
| T:cyberparts | term | サイバーパーツ | サイバーパーツ | Saibāpātsu | cyber parts | — | — | サイバー化 is "cyberized", サイバーアイ "Cyber Eye"; see T:cybernetic | script | 2026-11-23 |
| T:bountyhunter | term | 賞金稼ぎ | しょうきんかせぎ | Shōkinkasegi | bounty hunter | — | — |  | script | 2026-11-23 |
| T:gakujutsu | term | 学術研究都市 | がくじゅつけんきゅうとし | Gakujutsukenkyūtoshi | Academic Research City | — | — | nickname of the mutants' town under Kanda; in quotation marks, as in the Japanese; 研究都市 on its own, from someone who has only heard of it, is "a research city" (ms0018) | script | 2026-11-23 |
| T:kagemusha | term | 影武者 | かげむしゃ | Kagemusha | body double | — | — | the Bael the Resistance killed, in town talk | script | 2026-11-23 |
| T:millhospital | term | ミレニアム総合病院 | ミレニアムそうごうびょういん | Mireniamusōgōbyōin | Millennium General Hospital | — | — | the area label ミレニアム病院 is Millennium Hospital (N:area:m0053); ミレニアム教団 is "the Millennium sect" | script | 2026-11-23 |
| T:hanayashiki | term | 花屋敷 | はなやしき | Hanayashiki | Hanayashiki | — | — | the real Asakusa amusement park, as a townsperson names it (ms0008 0:20); the game's area is 御花屋敷: Ohana Yashiki (N:area:m0023) | script | 2026-11-23 |
| T:saigo | term | 西郷 | さいごう | Saigō | Saigo | — | — | the statue of Saigo Takamori in Ueno | script | 2026-11-23 |
| T:izumi | term | 泉 | いずみ | Izumi | spring | — | — | the healing spring of the Grand Pleasure Quarter; lower case in a sentence | script | 2026-11-23 |
| T:fudo | term | 不動様 / 不動さん | ふどうさま | Fudōsama | Fudo-sama / the Fudo | — | — | the deity of the Goshiki Fudo temples (T:goshiki) as townspeople name him; 不動さん of a temple is "Fudo temple", 不動像 "Fudo statue", ほこら "little shrine", 五色の不動 "the Fudo of the five colors" | script | 2026-11-23 |
| T:kuuchuujou | term | 空中城 | くうちゅうじょう | Kūchūjō | castle in the sky | — | — | Bael's Castle over the Tocho, in town talk | script | 2026-11-23 |
| T:torii | term | 西洋鳥居 | せいようとりい | Seiyōtorii | Western-style torii gate | — | — | provisional. What stands where Gokokuji Temple burned (ms0009 0:28) | script | 2026-11-23 |
| T:zashiki | term | 座敷童 | ざしきわらし | Zashikiwarashi | zashiki-warashi | — | — | kept and glossed in the line: "a zashiki-warashi, a house spirit"; the speaker tag 座敷童子 is Zashiki-Warashi (ms0021) | script | 2026-11-23 |
| T:kodomonokuni | term | 子供だけの国 | こどもだけのくに | Kodomodakenokuni | a country of nothing but kids | — | — | the children's town under Yaesu, as a boy calls it | script | 2026-11-23 |
| T:kuwabara | term | くわばらくわばら | くわばらくわばら | Kuwabarakuwabara | Heaven preserve us | — | — | a charm against misfortune, adapted | script | 2026-11-23 |
| T:akumatsukai | term | 悪魔使い | あくまつかい | Akumatsukai | demon tamer | — | — | provisional. One who commands demons: a visitor's word for the hero (ms000b) | script | 2026-11-23 |
| T:princehotel | term | プリンスホテル | プリンスホテル | Purinsuhoteru | the Prince Hotel | — | — | the script's name for the hotel in Shinagawa; the area label 品川ホテル is Shinagawa Hotel (N:area:m0029) | script | 2026-11-23 |
| T:kokuritsu | term | 国立劇場 | こくりつげきじょう | Kokuritsugekijō | the National Theatre | — | — | a real theater: its own spelling kept | script | 2026-11-23 |
| T:discard | term | を…個捨てます | — | — | x(number) will be discarded. | — | — | the bag-full routine (ms000b 0:4): the item's name, " x", the number, " will be discarded." | script | 2026-11-23 |
| T:sakusen | term | 作戦 | さくせん | Sakusen | operation | — | — | the Devil Busters' operation; 作戦を遂行する is "start the operation" on the radio, "carry out" elsewhere | script | 2026-11-23 |
| T:hall | term | ホール | ホール | Hōru | the hall | — | — | the great hall of Bael's castle, where intruders would be seen | script | 2026-11-23 |
| T:laborarea | term | 労働エリア / 強制労働エリア | — | — | labor area / forced-labor area | — | — | B1F and below in Bael's castle; see T:laborer | script | 2026-11-23 |
| T:danyakuko | place | 弾薬庫 | だんやくこ | Dan'yakuko | ammunition depot | — | — | blown up in the Resistance operation (爆破: "blow", "the blasting of"); 武器庫 is "armory" (T:armory) | script | 2026-11-23 |
| T:horyo | term | 捕虜を連行中 | ほりょをれんこうちゅう | Horyōrenkōchū | escorting a prisoner | — | — | the party's cover story inside Bael's castle | script | 2026-11-23 |
| T:betsubutai | term | 別部隊 | べつぶたい | Betsubutai | another unit; the other unit | — | — | the Resistance unit that frees the laborers | script | 2026-11-23 |
| T:chosenjo | term | 挑戦状 | ちょうせんじょう | Chōsenjō | written challenge | — | — | Adonis's letter to the hero (書状: "letter"; 追伸: "P.S."; 一騎打ち: "single combat"; 磔: "crucified") | script | 2026-11-23 |
| T:haguremono | term | はぐれ者 | はぐれもの | Haguremono | outcast | — | — | what Sonoda and Rui call the party after Pentagramma cast them out (追放: "cast out") | script | 2026-11-23 |
| T:hossa | term | 発作 | ほっさ | Hossa | attack | — | — | Mei's illness (肺を患って: "has bad lungs"); 布団 is "futon" | script | 2026-11-23 |
| T:shinken | term | 神剣 | しんけん | Shinken | the sacred sword | — | — | the Kusanagi Sword (N:item:319), which Ose holds; 神器 is "the sacred treasures" (T:regalia); 勾玉 "the magatama", 鏡 "the mirror" | script | 2026-11-23 |
| T:gense | term | 現世 | げんせ | Gense | the world of the living | — | — | as against Yomi. In Yomi 地上 is "the world above", 生者 "the living", "one of the living" | script | 2026-11-23 |
| T:keiyaku | term | 契約 | けいやく | Keiyaku | pact | — | — | Ose's 契約成立: "The pact is sealed"; 取引 is "bargain", 交渉 "talks" | script | 2026-11-23 |
| T:sotou | term | 地獄の総統 | じごくのそうとう | Jigokunosōtō | President of Hell | — | — | Ose's rank | script | 2026-11-23 |
| T:tsutome | term | 勤め | つとめ | Tsutome | duty | — | — | the hero's unfinished duty, in Hiruko's words and the Voice's | script | 2026-11-23 |
| T:tenseitai | term | 転生体 | てんせいたい | Tenseitai | reincarnation | — | — | 将門公の転生体: "Lord Masakado reborn"; 転生 in a sentence: "be reborn" | script | 2026-11-23 |
| T:meiun | term | 命運 | めいうん | Meiun | allotted span | — | — | Yomotsu-Shikome: the hero's time to die has not come | script | 2026-11-23 |
| T:sekiban | term | 石版 | せきばん | Sekiban | stone tablet; the tablet | — | — | ラビスシジルの石版: "the Lapis Sigil tablet" (N:item:190), in which Lamashtu seals Marduk; くさび文字 is "cuneiform" | script | 2026-11-23 |
| T:kashi | term | 仮死状態 | かしじょうたい | Kashijōtai | deathlike state | — | — | how Nishino lay before his soul met Marduk | script | 2026-11-23 |
| T:ikai | term | メソポタミアの異界 | メソポタミアのいかい | Mesopotamianoikai | the otherworld of Mesopotamia | — | — | where Nishino's soul met Marduk; 地上, seen from there, is "the earthly world" | script | 2026-11-23 |
| T:rinne | term | 輪廻転生 | りんねてんしょう | Rinnetenshō | the cycle of rebirth | — | — | Lamashtu's curse on Marduk | script | 2026-11-23 |
| T:kanbu | term | 幹部クラス | かんぶクラス | Kanbukurasu | officer class | — | — | Yamase's standing among the demons' human servants; Pentagramma's 幹部 are its "officers" (ms005b) | script | 2026-11-23 |
| T:hatter | term | 帽子屋 | ぼうしや | Bōshiya | the Hatter | — | — | one of Dr. Hirasawa's demi-humans; mentioned only | script | 2026-11-23 |
| T:kichigai | term | 概知外博士 | きちがいはかせ | Kichigaihakase | the "out-there" professor | — | — | a pun on "beyond the known" and a word for madman; first in ms0004 | script | 2026-11-23 |
| T:jinzo | term | 人造人間 | じんぞうにんげん | Jinzōningen | artificial human | — | — | Dr. Hirasawa's own gloss of demi-human | script | 2026-11-23 |
| T:ikoku | term | 異刻式懐中時計 | いこくしきかいちゅうどけい | Ikokushikikaichūdokei | other-time pocket watch | — | — | the Clock Rabbit's fancy: time obeys the watch | script | 2026-11-23 |
| T:wani | term | 伸縮自在の鰐 | しんしゅくじざいのわに | Shinshukujizainowani | the telescopic crocodile | — | — | the Clock Rabbit's great question | script | 2026-11-23 |
| T:tougijo | term | 闘技場 | とうぎじょう | Tōgijō | the arena | — | — | at Ariake, where Kunitsukami and mutants fight to better one another; 闘技 is "the bouts", 勝ち抜く "win through"; also the arena at the center of the Shinjuku Ground Zero coliseum, where the duel with Adonis is fought (ms0062) | script | 2026-11-23 |
| T:doumei | term | 同盟 | どうめい | Dōmei | alliance | — | — | between the Amatsukami and the Kunitsukami; 和解 is "peace", 申し出 / 申し入れ "the offer", 提案 "proposal" | script | 2026-11-23 |
| T:goishi | term | 御遺志 | ごいし | Goishi | will | — | — | Hiruko's dying wish: "Hiruko-sama's will" | script | 2026-11-23 |
| T:hojin | term | 法陣 | ほうじん | Hōjin | magic circle | — | — | Decarabia, 法陣を司る者: "a master of magic circles"; 五芒星 (the script writes 五芳星) is "pentagram" | script | 2026-11-23 |
| T:hinomoto | term | 日の本 | ひのもと | Hinomoto | the Land of the Sun | — | — | Take-Minakata's old word for Japan | script | 2026-11-23 |
| T:chinogishiki | term | 血の儀式 | ちのぎしき | Chinogishiki | blood rite | — | — | Abaddon's rite, in truth torture; 生贄 is "sacrifice". 儀式 is "rite" throughout (the rite of Initiation, rite of resurrection) | script | 2026-11-23 |
| T:jumon | term | 呪文 | じゅもん | Jumon | spell | — | — | 呪文を唱えた: "chanted a spell" (Rui, ms0013); a healing spell is "cast" (Adonis, ms0005) | script | 2026-11-23 |
| T:koibito | term | 恋人 | こいびと | Koibito | sweetheart | — | — | the heroine as others speak of her to the hero (Kusaka, Rui): "your sweetheart". The item names keep "Lover's" (Lover's Left Arm); Leraje's 想い人 (of the heroine, to the hero) is "sweetheart" too (ms0061) | script | 2026-11-23 |
| T:rou | term | 牢 | ろう | Rō | cell | — | — | the cells of Abaddon's dungeon; 鍵 is "lock", 鍵を壊しにかかった "set about breaking the lock", 幽閉 "locked up" | script | 2026-11-23 |
| T:gekitai | term | 悪魔撃退プログラム | あくまげきたいプログラム | Akumagekitaipuroguramu | Demon Repulsion Program | — | — | the program Harajuku Shelter completes and sends out; in quotation marks as in the Japanese (ms0014); in the heroine's room she and the two seniors work out that it carried a demon turned into data, データ化された悪魔 (ms0027) | script | 2026-11-23 |
| T:zombievirus | term | ゾンビウイルス | ゾンビウイルス | Zonbiuirusu | zombie virus | — | — | lower case; 感染者 is "those infected" | script | 2026-11-23 |
| T:id | term | イド | イド | Ido | the id | — | — | the deepest part of the mind; 精神の海 is "the sea of your mind", 深淵 "abyss" (Yoshino-hime, ms0014) | script | 2026-11-23 |
| T:zenjidai | term | 前時代 | ぜんじだい | Zenjidai | the old age | — | — | the world before the shelters: "the old age" in speech (Kusaka, Hayasaka, Yamase), "a past age" in narration (ms0011) | script | 2026-11-23 |
| T:jumokuarea | term | 樹木エリア | じゅもくエリア | Jumokueria | tree area | — | — | a part of the Farm: "the Farm's tree area" (ms0014) | script | 2026-11-23 |
| T:sentai | term | 戦隊モノ | せんたいもの | Sentaimono | hero squad show | — | — | Yamase's joke about the squad: 紅一点 is "our one girl", 黄色いヤツ "the yellow one"; おたく is "nerd" | script | 2026-11-23 |
| T:shimenawa | term | しめ縄 | しめなわ | Shimenawa | shimenawa | — | — | kept in Japanese; glossed once ("a sacred rope of straw"), then also "the rope" (ms0015) | script | 2026-11-23 |
| T:iwato | term | 岩戸 | いわと | Iwato | the rock door | — | — | the great rock that closes Takamagahara off from the world of the living; 大岩 is "the great rock", 光の穴 "hole of light" (ms0015) | script | 2026-11-23 |
| T:shinkai | term | 神界 | しんかい | Shinkai | divine realm | — | — | Takamagahara as Amaterasu names it; 人界 is "the human world", 下界 "the world below" (ms0015) | script | 2026-11-23 |
| T:shingon | term | 真言 | しんごん | Shingon | mantra | — | — | Jukai's chant; 呪法 is "spells", アストラル "astral" (アストラルの不動: "an astral Fudo"; "the astral form"), 本殿 "main hall" | script | 2026-11-23 |
| T:shisha | term | 使者 | ししゃ | Shisha | envoy | — | — | 和解の使者: "an envoy of peace"; 和解交渉: "peace talks"; see T:doumei | script | 2026-11-23 |
| T:tokoto | term | トコトノカジリ | トコトノカジリ | Tokotonokajiri | Tokoto no Kajiri | — | — | the spell Amaterasu gives, which calls forth her power. provisional: spelling unverified | script | 2026-11-23 |
| T:koudoufunou | term | 行動不能 | こうどうふのう | Kōdōfunō | unable to act | — | — | of a party member or ally who is down or disabled | script | 2026-11-23 |
| T:akashi | term | 証 | あかし | Akashi | token | — | — | what a voice demands at a sealed way: 三つの証 "the three tokens" (ms0015) | script | 2026-11-23 |
| T:ippanjin | term | 一般人 | いっぱんじん | Ippanjin | civilian | — | — | a shelter resident who is not a Devil Buster; 一般 is "the general public" (ms0016) | script | 2026-11-23 |
| T:lecture | term | レクチャー | レクチャー | Rekuchā | the lecture | — | — | what a recruit must have before any level but LOW is cleared; Hayasaka's 説明 is "briefing" (ms0016) | script | 2026-11-23 |
| T:kunren | term | 訓練 | くんれん | Kunren | training | — | — | トレーニング is also "training"; 試験 is "the exam"; ヘッドセット "headset", ヘッドギア "headgear", ポッド "pod" (ms0016) | script | 2026-11-23 |
| T:nyutaishiken | term | 入隊試験 | にゅうたいしけん | Nyūtaishiken | the entrance exam | — | — | the Devil Buster entrance exam. 能力試験 "aptitude test"; 筆記試験 "written test"; 実技試験 "practical test"; 試験資格 "exam eligibility"; 受験番号 "Candidate No."; 学位 "degree"; 市民クラス特Ｂ "citizen class Special B"; 管理ナンバー "control No." (ms0017) | script | 2026-11-23 |
| T:examparts | term | 悪魔形態分類学 | あくまけいたいぶんるいがく | Akumakeitaibunruigaku | Demon Morphology and Taxonomy | — | — | Part One of the aptitude test. Part Two, 対悪魔戦術学 ＭＡＧＩＣ: "Anti-Demon Tactics, MAGIC"; Part Three, 対悪魔戦術学 物理攻撃: "Anti-Demon Tactics, Physical Attack"; Part Four, 対悪魔会話戦術: "Demon Conversation Tactics". The exam is written as a textbook: no contractions (ms0017) | script | 2026-11-23 |
| T:juniku | term | 受肉 | じゅにく | Juniku | take flesh | — | — | how a demon gains a body in this world, in the exam. Also there: 火炎障壁 "fire barrier"; 威嚇射撃 "warning shots"; 眼力 "a stare"; 下弦の月 "last quarter" (ms0017) | script | 2026-11-23 |
| T:makai | term | 魔界 | まかい | Makai | the demon world | — | — | where the exam says the essence of magic lies. Atlus has used more than one name for it; plain words until the story shows more: provisional (ms0017) | script | 2026-11-23 |
| T:summondata | term | 召喚データ | しょうかんデータ | Shōkandēta | summoning data | — | — | a demon's data, bought and sold at a software shop; selling the data of a summoned demon sends it back to the demon world (ms010a) | script | 2026-11-23 |
| T:dde | term | ＤＤＥシステム | ＤＤＥシステム | ＤＤＥshisutemu | DDE system | — | — | named in the exam as indispensable for talking with demons safely; not explained there (ms0017) | script | 2026-11-23 |
| T:brandy | term | 合成ブランディー | ごうせいブランディー | Gōseiburandī | synthetic brandy | — | — | what the hero offers the heroine to settle her nerves (ms0017) | script | 2026-11-23 |
| T:ippankyoju | term | 一般居住区 | いっぱんきょじゅうく | Ippankyojūku | general residential area | — | — | where the shelter's ordinary residents live; the heroine lives there alone (ms0017); エリート居住区 is "the elite residential area", エリート階級 "elite class" (ms0025) | script | 2026-11-23 |
| T:jokan | term | 上官 | じょうかん | Jōkan | superior officer | — | — | エリート上官 is "an elite officer" (ms0017). After a family name it goes before the name as "Officer"; where a row cannot be placed before the name it follows as "my superior"; alone it is "the officer" or "sir" (ms001b) | script | 2026-11-23 |
| T:vision | term | ヴィジョン | ヴィジョン | Vijon | vision | — | — | the form in which the angel Phanuel appears: "a vision of Phanuel" (ms0018) | script | 2026-11-23 |
| T:brethren | term | 兄弟達 | きょうだいたち | Kyōdaitachi | my brethren | — | — | an angel's word for the other angels (ms0018) | script | 2026-11-23 |
| T:hitonoko | term | 人の子 | ひとのこ | Hitonoko | child of man | — | — | how gods and angels address a human (ms0010, ms0018) | script | 2026-11-23 |
| T:fukko | term | 復興 | ふっこう | Fukkō | reconstruction | — | — | 復興作業中 is "under reconstruction"; in speech also "rebuilding" (ms0018) | script | 2026-11-23 |
| T:kaikyu | term | 労働者階級 | ろうどうしゃかいきゅう | Rōdōshakaikyū | the working class | — | — | a shelter's lower class; 身分が上の人達 is "the people of high rank" (ms0018) | script | 2026-11-23 |
| T:dendo | term | サイバネック治療の殿堂 | — | — | the high temple of cybernetic treatment | — | — | what residents call Kusaka's laboratory in Ichigaya; 邪教の殿堂 is the Hall of Shadows (ms0018) | script | 2026-11-23 |
| T:virusprotect | term | 対ウイルスプロテクト | — | — | virus protection | — | — | what a shelter's computers run against demons sent in as data (ms0018) | script | 2026-11-23 |
| T:hikarabi | term | 干からびた | ひからびた | Hikarabita | dried up | — | — | of the heroine's parts carried too long outside a bio-tank; パーツを保存する is "preserve the parts", 保管 "store" (ms0007, ms0018) | script | 2026-11-23 |
| T:nishinocard | term | カードタイプのプロジェクター | カードタイプのプロジェクター | Kādotaipunopurojekutā | card-type projector | — | — | Nishino's keepsake (遺品: "something he left behind"): a card that shows a hologram of his wife Yoko and his son Chita. Sanshiro gives it to the hero in Akihabara, with the news that Nishino died at Gokokuji Temple in Astarte's flames (ms0019) | script | 2026-11-23 |
| T:souhonzan | term | 総本山 | そうほんざん | Sōhonzan | head temple | — | — | of the Baal Cult in Ueno and of Millennium in Otemachi; 大神殿 is "great temple" (ms0004, ms0019) | script | 2026-11-23 |
| T:guardian | term | ガーディアン（警備兵） | — | — | Guardian | — | — | Millennium's security troops; the stall in Akihabara sells their uniform, the item Guardian Uniform. ミレニアムベレー is "Millennium Beret": named in the script only, not in the item table (ms0019); as a speaker tag: SP:guardian (ms0024) | script | 2026-11-23 |
| T:gaibukioku | term | 外部記憶装置 | がいぶきおくそうち | Gaibukiokusōchi | external memory unit | — | — | sold in Akihabara beside the cyber parts; 飛行ユニット is "flight unit" (ms0019) | script | 2026-11-23 |
| T:net | term | ネットに潜る | ネットにもぐる | Nettonimoguru | dive into the net | — | — | a townsman's phrase for looking something up on the network (ms0019) | script | 2026-11-23 |
| T:firstaid | term | 応急処置 | おうきゅうしょち | Ōkyūshochi | first aid | — | — | 応急手当て and 応急措置 are also "first aid"; 蘇生した is "was revived", 回復した "recovered" (ms0000, ms0019) | script | 2026-11-23 |
| T:shutto | term | 出頭 | しゅっとう | Shuttō | report to | — | — | 管理部に出頭せよ is "report to Administration"; 自宅で待機 is "stand by in your room" (ms001a) | script | 2026-11-23 |
| T:jushosha | term | 重傷者 | じゅうしょうしゃ | Jūshōsha | the badly wounded | — | — | "the wounded" where the line is tight; 蘇生処置 is "resuscitation" (ms001a) | script | 2026-11-23 |
| T:kodokiroku | term | 行動記録 | こうどうきろく | Kōdōkiroku | action log | — | — | what Newton transmits in place of speech (ms001a) | script | 2026-11-23 |
| T:sokuteiki | term | 測定機 | そくていき | Sokuteiki | gauge | — | — | the gas gauge of a chemical warfare suit (ms001a) | script | 2026-11-23 |
| T:hyoigensho | term | 悪魔憑依現象 | あくまひょういげんしょう | Akumahyōigenshō | demonic possession | — | — | what turns a shelter's people into demons once its barrier is gone. 悪魔化 is "turn demon", "turned into demons"; ゾンビ化 "turned zombie"; 霊的清浄さ "spiritual purity" (ms001b) | script | 2026-11-23 |
| T:reitai | term | 霊体 | れいたい | Reitai | spirit | — | — | 霊体悪魔 is "spirit demons", 霊体反応 "spirit reading" (ms001b) | script | 2026-11-23 |
| T:kanseiroom | term | 管制コンピュータールーム | — | — | control computer room | — | — | on B9F of Hatsudai Shelter; also written 管制コンピューター室. 網膜キー is "retinal key" (ms001b) | script | 2026-11-23 |
| T:shokuryoko | term | 食料庫 | しょくりょうこ | Shokuryōko | food store | — | — | in Hatsudai Shelter; 配給食 is "rations" (ms001b) | script | 2026-11-23 |
| T:factory | term | ファクトリー | ファクトリー | Fakutorī | the Factory | — | — | a part of the Farm, beside the 開発施設 ("development labs"); visitors need a permit from Administration (ms001b) | script | 2026-11-23 |
| T:shokudo | term | 食堂（初台） | しょくどう | Shokudō | dining hall | — | — | in Hatsudai Shelter. 大食堂 is "the main dining hall"; エリート専用の食堂 "a dining room for the elite only"; 厨房 and 調理場 "the kitchen"; ＤＢ食 "DB meals" (ms001c). Under Bael's castle 食堂 is the mess hall (T:messhall) | script | 2026-11-23 |
| T:ration | term | レーション（文中） | — | — | rations | — | — | the items are Ration (N:item:2) and Ration Pack (N:item:9); in a sentence, "rations". 合成肉ステーキ is "synthetic meat steak", 冷凍カキフライ "frozen fried oysters" (ms001c) | script | 2026-11-23 |
| T:minkanjin | term | 民間人 | みんかんじん | Minkanjin | civilians | — | — | 一般人 is also "civilian" (T:ippanjin); the shelter's シールド is "the shield" (ms001c) | script | 2026-11-23 |
| T:kinshin | term | 謹慎 | きんしん | Kinshin | confinement | — | — | Unit 2's punishment after Harajuku: confined to quarters. 謹慎処分 and 謹慎中 follow it (ms001d, ms001e); the order itself, 自宅謹慎を命ずる, is "are confined to quarters" (ms0030) | script | 2026-11-23 |
| T:chokutsu | term | 直通エレベーター | ちょくつうエレベーター | Chokutsūerebētā | the direct elevator | — | — | in Hatsudai Shelter; its doors are "the elevator doors" (ms001d) | script | 2026-11-23 |
| T:reitekijiba | term | 霊的磁場 | れいてきじば | Reitekijiba | spiritual magnetic field | — | — | its abnormal rise is Administration's account of the spirit demons in the shelter (ms001d); Yamase's reading is that with the field high the people inside the shelter are producing the spirit demons themselves (ms0029) | script | 2026-11-23 |
| T:poltergeist | term | ポルターガイスト | ポルターガイスト | Porutāgaisuto | poltergeist | — | — | what a resident calls the spirit demons (霊体悪魔) drifting in the shelter (ms001d) | script | 2026-11-23 |
| T:tennen | term | 天然 | てんねん | Tennen | real; natural | — | — | against 人工物, "the artificial stuff". "real" for food and drink (天然ウイスキー real whiskey, 天然ほうれん草 real spinach); "natural" for 天然酵母 (natural-yeast bread) and 天然素材 (natural fabric) (ms001d) | script | 2026-11-23 |
| T:hakaigo | term | 破壊後 | はかいご | Hakaigo | the age after the Cataclysm | — | — | the years since the Great Cataclysm (T:daihakai); 前時代 is "the old age" (ms001d) | script | 2026-11-23 |
| T:ddc | term | ＤＤＣ | ＤＤＣ | ＤＤＣ | DDC | — | — | Digital Devil Communicator (デジタル・デビル・コミュニケーター), the program for talking with demons at low risk (ms001e); the script also writes Ｄ.Ｄ.Ｃ and Ｄ.Ａ.Ｓ with dots: still DDC and DAS (ms0058); the DB Hotline spells the programs out with dots and brackets: still DDC [Digital Devil Communicator], DDS [Digital Devil Summoner], DAS [Devil Analyze System]; the map programs are ANS [Auto Navigation System] and AMS [Auto Map Scanner], both without dots (ms006a) | script | 2026-11-23 |
| T:magbattery | term | ＭＡＧバッテリー | ＭＡＧバッテリー | ＭＡＧbatterī | MAG Battery | — | — | the Arm Terminal function that collects living Magnetite from defeated demons and stores it (ms001e) | script | 2026-11-23 |
| T:mapper | term | マッパー | マッパー | Mappā | the Mapper | — | — | the Arm Terminal's map program; オートマッピング is "Auto Mapping", ナビゲーション・プログラム "navigation programs" (ms001e); Emi's improved Auto Mapping and her upgrade of the Mapper are installed on the recruits' first day; コンフィグ is "Config" (ms0025); on the route where the hero fails the exam, Yamase's gift of his modded Arm Terminal comes with Auto Mapping and his own version of the lecture (ms0028) | script | 2026-11-23 |
| T:tochoku | term | 当直 | とうちょく | Tōchoku | on duty | — | — | a unit's duty shift in the squad room. 非番 is "off duty", 交代の時間 "the shift change", 解散 "Dismissed" (ms001e); also of the pair on duty in Pentagramma's squad room (ms005b) | script | 2026-11-23 |
| T:jittaika | term | 実体化 | じったいか | Jittaika | materialize | — | — | a demon taking form in this world from its data and living Magnetite (ms001e) | script | 2026-11-23 |
| T:seishinmaho | term | 精神魔法 | せいしんまほう | Seishinmahō | mind magic | — | — | magic that works on the mind. 魔界植物系悪魔 is "a plant-type demon of the demon world" (ms001e) | script | 2026-11-23 |
| T:kyutoshitsu | term | 給湯室 | きゅうとうしつ | Kyūtōshitsu | kitchenette | — | — | off the squad room; ロッカールーム is "the locker room" (ms001e) | script | 2026-11-23 |
| T:kogatatsushinki | term | 小型通信機 | こがたつうしんき | Kogatatsūshinki | small radio | — | — | given to the hero with the heroine's ID card (ms001e) | script | 2026-11-23 |
| T:kyuenbutai | term | 原宿救援部隊 | はらじゅくきゅうえんぶたい | Harajukukyūenbutai | Harajuku relief unit | — | — | Nishino's name for the volunteers who go against orders; the 救援部隊 asked of other units is "a rescue party" (ms001e) | script | 2026-11-23 |
| T:cho | term | 超（山瀬の口癖） | ちょう | Chō | ultra | — | — | Yamase's tic: 超俺様 "the ultra-great me", 超アームターミナル "Ultra Arm Terminal", 超ＤＢ "ultra DBs"; Hayasaka mocks it. 俺様 is "the great me" (ms001e) | script | 2026-11-23 |
| T:tekisei | term | 適性検査 | てきせいけんさ | Tekiseikensa | suitability test | — | — | the part of the entrance exam that asks seven questions and gives a reading of character (性格判断) by the answers; 能力試験 is the aptitude test (ms001f) | script | 2026-11-23 |
| T:hinikutai | term | 非肉体系悪魔 | ひにくたいけいあくま | Hinikutaikeiakuma | bodiless demon | — | — | 非肉体悪魔 likewise (ms0017, ms001f) | script | 2026-11-23 |
| T:denjiba | term | 電磁場シールド | でんじばシールド | Denjibashīrudo | electromagnetic shield | — | — | raised area by area to confine a demon (ms001f) | script | 2026-11-23 |
| T:tsushinkiko | term | 通信機構 | つうしんきこう | Tsūshinkikō | communication system | — | — | the shelter's; stopped by an order from the main computer (メインコンピューター) in the control computer room (ms0016, ms001f) | script | 2026-11-23 |
| T:recreation | term | レクリエーション施設 | — | — | recreation facility | — | — | on B6F of Hatsudai Shelter; 居住区 is "the residential area" (ms001f); Ｂ１０居住区 "the B10 residential area" (ms0023) | script | 2026-11-23 |
| T:dokun | term | ドクン | ドクン | Dokun | Thump | — | — | a heartbeat in narration: ドクンッ！ "Thump!", ドクッ！！！ "Thump!!!" (ms001f) | script | 2026-11-23 |
| T:joisha | term | 上位者 | じょういしゃ | Jōisha | Superior | — | — | the chosen rank among Millennium's believers: "a Superior", "Superiors" (ms0020, ms0024); 階級 in Millennium is "rank" | script | 2026-11-23 |
| T:meikyu | term | 迷宮 | めいきゅう | Meikyū | labyrinth | — | — | under Ueno Temple (ms0020); also the one in the Ginza rumor of the magic box (ms0026) | script | 2026-11-23 |
| T:ikenie | term | 生贄の儀式 | いけにえのぎしき | Ikenienogishiki | sacrificial rites | — | — | the Baal Cult's, at Ueno. 生贄 is "sacrifice", 贄 "offering", 祭壇 "altar" (ms0004, ms0020) | script | 2026-11-23 |
| T:yokai | term | 妖怪 | ようかい | Yōkai | yokai | — | — | the native spirits of Japan, set against 外来の悪魔, "the foreign demons". Not italic; the same form in the plural (ms0009, ms0021). お化け is "ghosts", お化け屋敷 "the haunted house", 天狗 "tengu" | script | 2026-11-23 |
| T:himorogi | term | ひもろぎ | ひもろぎ | Himorogi | himorogi | — | — | a mirror joined to a sakaki branch, said to open a door to another dimension (ms0021) | script | 2026-11-23 |
| T:sentotype | term | 戦闘タイプ | せんとうタイプ | Sentōtaipu | combat type | — | — | the role Administration gives a new Devil Buster from the exam: コンピューター戦 "computer combat", 格闘戦 "hand-to-hand combat", 射撃戦 "firearms combat", 魔法戦 "magic combat" (ms0022) | script | 2026-11-23 |
| T:tsuishi | term | 追試 | ついし | Tsuishi | retest | — | — | a second sitting of the entrance exam, asked for by reply to the failure notice; 再試験に臨む is "sit the exam again" (ms0022) | script | 2026-11-23 |
| T:reianshitsu | term | 霊安室 | れいあんしつ | Reianshitsu | the morgue | — | — | in Hatsudai Shelter; 死体安置ＢＯＸ is "a body locker" (ms0023) | script | 2026-11-23 |
| T:sennen | term | 千年王国 | せんねんおうこく | Sennen'ōkoku | the Thousand-Year Kingdom | — | — | the kingdom Millennium means to build; ひな形 is "a model" of it; 王道楽土 "a paradise of righteous rule" (ms0024) | script | 2026-11-23 |
| T:templeknight | term | テンプルナイト | テンプルナイト | Tenpurunaito | Temple Knight | — | — | Atlus; a believer of Millennium calls his own order this (ms0024) | script | 2026-11-23 |
| T:daishisai | term | 大司祭 | だいしさい | Daishisai | High Priest | — | — | Millennium's highest rank after Maitreya; 大司祭様 is "the High Priest". See CH:belphegor (ms0024) | script | 2026-11-23 |
| T:yureidensha | term | 幽霊電車 | ゆうれいでんしゃ | Yūreidensha | ghost train | — | — | the driverless subway train (地下鉄, "subway") from before the Great Cataclysm that comes into 幻の新橋駅, "the phantom Shinbashi Station", at the new moon and carries its riders to Shinagawa Aquarium Station (ms0026) | script | 2026-11-23 |
| T:hiromi | term | ＨＩＲＯＭＩ | ＨＩＲＯＭＩ | ＨＩＲＯＭＩ | HIROMI | — | — | Yamase's modded Arm Terminal, which he gives the hero who failed the exam; its "family name" is ＭＡＤ－ＷＡＤＡ: MAD-WADA. He calls it ヒロミちゃん: Hiromi-chan, and "she" (ms0028) | script | 2026-11-23 |
| T:ako | term | ＡＫＯ | ＡＫＯ | ＡＫＯ | AKO | — | — | Yamase's favorite gun; he says ＡＫＯちゃん: AKO-chan (ms0029) | script | 2026-11-23 |
| T:akumabarai | term | 悪魔祓い | あくまばらい | Akumabarai | exorcism | — | — | in quotation marks: Nishino's plan to taunt a possessing demon (挑発: taunt) into leaving its host of its own accord (ms0029) | script | 2026-11-23 |
| T:arashi | term | 嵐を呼ぶ剣 | あらしをよぶつるぎ | Arashioyobutsurugi | Storm-Calling Sword | — | — | provisional: my wording. Baal's treasure, in quotation marks (ms002b) | script | 2026-11-23 |
| T:mato | term | 魔都 | まと | Mato | city of demons | — | — | in the endings: Tokyo under its new ruler; 魔族 there is "demonkind" and 魔性の女 "a bewitching woman" (ms002c) | script | 2026-11-23 |
| T:trailer | term | トレーラー | トレーラー | Torērā | trailer | — | — | the truck Pentagramma sends into the labor camp with the party aboard (ms0030) | script | 2026-11-23 |
| T:dema | term | デマ | デマ | Dema | false alarm | — | — | of the call for help from Harajuku (ms001e, ms0030); of the rumor about Watanabe it is "lie" (ms0004) | script | 2026-11-23 |
| T:gijutsujin | term | 技術陣 | ぎじゅつじん | Gijutsujin | engineers | — | — | the shelter's technical staff; 技術陣の派遣を要請する is "ask for engineers to be sent" (ms001e, ms0030) | script | 2026-11-23 |
| T:tsushinmode | term | 通信モード | つうしんモード | Tsūshinmōdo | radio mode | — | — | of the Arm Terminal; ＯＮ stays "ON" (ms001a, ms0030) | script | 2026-11-23 |
| T:taieki | term | 退役処分 | たいえきしょぶん | Taiekishobun | discharge | — | — | being put out of the Devil Busters, which Nishino will not let happen to his squad (ms0030) | script | 2026-11-23 |
| T:ochakai | term | お茶会 | おちゃかい | Ochakai | tea party | — | — | Alice's daily tea party (ms0032) | script | 2026-11-23 |
| T:kenzoku | term | 眷族 | けんぞく | Kenzoku | kindred | — | — | a demon lord's followers: "my kindred"; written 倦族 in ms0032 | script | 2026-11-23 |
| T:chiryohi | term | 治療費 | ちりょうひ | Chiryōhi | treatment fee | — | — | heading of the bill at a place of healing ("Treatment fee"); "fee" in speech (ms0007, ms0008, ms0033) | script | 2026-11-23 |
| T:shikaku | term | 資格 | しかく | Shikaku | eligibility | — | — | eligibility to sit the Devil Buster entrance exam: 資格が取れた is "my eligibility came through" (ms0017, ms0034) | script | 2026-11-23 |
| T:blouson | term | ＤＢブルゾン | ＤＢブルゾン | ＤＢburuzon | DB Blouson | — | — | the jacket of the Devil Buster uniform; ブルゾン alone is "blouson". The hero wears his father's: a real old-style one (旧ブルゾン) of natural fabric, while replicas are in fashion (ms0017, ms0034) | script | 2026-11-23 |
| T:kaigishitsu | term | 会議室 | かいぎしつ | Kaigishitsu | meeting room | — | — | where the candidates wait for the exam results (ms0034); the Tocho's 会議室 on 45F is the "meeting room" too (ms005d) | script | 2026-11-23 |
| T:minordevil | term | マイナーデヴィル | マイナーデヴィル | Mainādeviru | Minor Devil | — | — | provisional: the kind of demon met in the entrance exam and staged in the squad room; not checked against the tables (ms0034) | script | 2026-11-23 |
| T:iriguchi | term | 入口 | いりぐち | Iriguchi | Entrance | — | — | on the entrance signs of the city map: "X Entrance"; 地下鉄入口 alone is "Subway Entrance". The menu under a sign is "Go in" and "Leave" (ms0035) | script | 2026-11-23 |
| T:keiohdept | term | 慶王デパート | けいおうデパート | Keiōdepāto | Keioh Department Store | — | — | provisional, as Keioh Lumine (N:area:m000b): 慶王 for 京王 (ms0035) | script | 2026-11-23 |
| T:otemachichika | term | 大手町地下 | おおてまちちか | Ōtemachichika | Otemachi Underground | — | — | an entrance sign of the city map (ms0035) | script | 2026-11-23 |
| T:yasukuni | term | 靖国神社 | やすくにじんじゃ | Yasukunijinja | Yasukuni Shrine | — | — | an entrance sign of the city map (ms0035) | script | 2026-11-23 |
| T:yoyogichika | term | 代々木地下労働キャンプ | よよぎちかろうどうキャンプ | Yoyogichikarōdōkyanpu | Yoyogi Underground Labor Camp | — | — | the fuller name on the entrance sign; the area label is Yoyogi Labor Camp (N:area:m0004) (ms0035) | script | 2026-11-23 |
| T:zensenkichi | term | レジスタンス前線基地 | レジスタンスぜんせんきち | Rejisutansuzensenkichi | Resistance Forward Base | — | — | the fuller name on the entrance sign; the area label is Resistance Base (N:area:m0083) (ms0035) | script | 2026-11-23 |
| T:platform | term | プラットホーム | プラットホーム | Purattohōmu | Platform | — | — | X駅プラットホーム is "X Station Platform" on the subway signs; 線路 is "the tracks" (ms0036) | script | 2026-11-23 |
| T:takarabako | term | 宝箱 | たからばこ | Takarabako | treasure chest | — | — | "chest" after the first mention; 宝箱をあきらめる is "give up on the chest" (ms0037) | script | 2026-11-23 |
| T:trap | term | トラップ | トラップ | Torappu | trap | — | — | 解除する is "disarm", 作動した "went off", 仕掛けられていた "was trapped" (ms0037) | script | 2026-11-23 |
| T:tensosochi | term | 転送装置 | てんそうそうち | Tensōsōchi | transfer device | — | — | 転送 is "transfer"; the menu is "Transfer" and "Leave", with α and β spelled out; a 受信専用 device is "receive-only" (ms0038) | script | 2026-11-23 |
| T:slotlabels | term | 格闘武器： | かくとうぶき | Kakutōbuki | Melee: | — | — | the equipment slot labels of the shop list, kept short for a field of 30 cells shared with the item name: 格闘武器 Melee, 射撃武器 Firearm, 弾丸 Ammo, 頭部防具 Head, 胴部防具 Body, 腕部防具 Arms, 脚部防具 Legs, 副装備品 Accessory; 無し None (ms0039) | script | 2026-11-23 |
| T:bannin | term | 番人 | ばんにん | Bannin | keeper | — | — | the keeper of a spring; 泉の守護者 is "the spring's guardian" (ms003a) | script | 2026-11-23 |
| T:kinkai | term | 金塊？ | きんかい | Kinkai | Gold Bar? | — | — | plain text in the script, not an item of the item table; the question mark is part of it (ms003a) | script | 2026-11-23 |
| T:elevatormenu | term | 外へ出る | そとへでる | Sotohederu | Step out | — | — | the way out in the elevator menus. Floors are written as the Japanese in ASCII: 45F, B5. 展望台 is "Observation Deck" (ms003b) | script | 2026-11-23 |
| T:fixedterminal | term | ターミナル | ターミナル | Tāminaru | terminal | — | — | the fixed terminals, not the Arm Terminal (T:terminal). Their menu: ターミナル間転送 "Transfer between terminals", ＡＭＳデータ配布 "AMS data distribution", 個人データの管理 "Manage personal data", 終了 "Exit" (ms003c) | script | 2026-11-23 |
| T:tensosaki | term | 転送先 | てんそうさき | Tensōsaki | destination | — | — | "Dest." in the 6-cell heading of the list of destinations (ms003c) | script | 2026-11-23 |
| T:tanmatsu | term | コンピューターの端末 | コンピューターのたんまつ | Konpyūtānotanmatsu | computer terminal | — | — | found in the dungeons: the Arm Terminal connects to it and downloads DAS, AMS and DDS data and programs. セーバー is "Saver", ウイルスプログラム "virus program", 戦闘プログラム "combat programs", プロテクト "protection" (ms003d) | script | 2026-11-23 |
| T:kongotomo | term | 今後ともよろしく | こんごともよろしく | Kongotomoyoroshiku | Pleased to meet you. | — | — | the series' set greeting of a new ally, in its plain form; each way of speaking has its own wording in ms003e entry 26 | script | 2026-11-23 |
| T:ko | term | 香 | こう | Kō | incense | — | — | 香を焚く "burn incense", 炉 "burner". The names are the item table's; in the 12-cell list of ms003f they drop the word "Incense" (Warrior, Earth and so on) | script | 2026-11-23 |
| T:drinks | term | ファキールノック | ファキールノック | Fakīrunokku | Fakir Knock | — | — | the first of the bar's ten drinks, occult puns in katakana: Fakir Knock, Tobios Pot, Bloody Padma, Transmule, Third Eye, Causal Cream, Hypno Punch, Esbat Yoni, Notarikon Tree, Orgone Fizz. Tobios Pot (トビオスポット) and Transmule (トランスミュール) are provisional (ms0040) | script | 2026-11-23 |
| T:kosokudoro | term | 高速道路 | こうそくどうろ | Kōsokudōro | expressway | — | — | signs "Expressway Entrance" and "Expressway Exit" (ms0041) | script | 2026-11-23 |
| T:subwaylines | term | 丸ノ内線 | まるのうちせん | Marunōchisen | Marunouchi Line | — | — | the subway lines on the platform signs, the real ones: 丸ノ内線 Marunouchi Line, 千代田線 Chiyoda Line, 日比谷線 Hibiya Line, 銀座線 Ginza Line, 有楽町線 Yurakucho Line; 臨海新交通 is "Rinkai New Transit". A sign X駅・Y線 is "X Station, Y Line" (ms0044) | script | 2026-11-23 |
| T:homen | term | 方面 | ほうめん | Hōmen | Toward | — | — | in the menus of directions on a platform: X方面 is "Toward X"; 線路に降りる "Climb down to the tracks" (ms0044) | script | 2026-11-23 |
| T:zmv | term | ＺＭＶ | ＺＭＶ | ＺＭＶ | ZMV | — | — | the virus in the blood of anyone a zombie has bitten or scratched: death within hours, and the body then turns into a zombie (ゾンビ化: "turn"). 血清 is "serum", 血液検査 "blood test" (ms0051) | script | 2026-11-23 |
| T:clean | term | クリーン化 | — | — | clear | — | — | Nishino's plan in the siege: wipe out the zombies floor by floor and "clear" each floor in turn; 侵入口 "ways in", 網膜ＩＤ "retinal ID" (ms0051) | script | 2026-11-23 |
| T:uketsuke | term | 受け付け | うけつけ | Uketsuke | reception desk | — | — | of the medical floor; 薬剤カウンター "pharmacy counter", 病室 "sickroom", 病棟 "ward", カルテ "chart" (ms0051) | script | 2026-11-23 |
| T:sosei | term | 蘇生システム | そせいシステム | Soseishisutemu | revival system | — | — | the machine in the treatment room of Hatsudai Shelter; 救命システム is "life-saving system", 治療システム "treatment system". 蘇生 is "revive" and "revival" (ms0052) | script | 2026-11-23 |
| T:osen | term | ゾンビ汚染 | ゾンビおせん | Zonbiosen | zombie infection | — | — | 汚染 of zombies is "infection", 汚染源 "the source of an infection"; the virus is ZMV (ms0052) | script | 2026-11-23 |
| T:yakkyoku | term | 薬局 | やっきょく | Yakkyoku | pharmacy | — | — | the room next to the reception desk of the medical floor; its counter is the "pharmacy counter" (ms0052) | script | 2026-11-23 |
| T:boxlock | term | ＢＯＸロック | ＢＯＸロック | ＢＯＸrokku | car lock | — | — | an elevator car of Hatsudai Shelter locked on its floor; ＢＯＸロックを解除する is "release the car lock" (ms001d, ms0053) | script | 2026-11-23 |
| T:shogo | term | 網膜照合 | もうまくしょうごう | Mōmakushōgō | retinal check | — | — | reading the eye at a door with a retinal key; 溶接を解く is "cut the weld" (ms0053) | script | 2026-11-23 |
| T:forum | term | フォーラム | フォーラム | Fōramu | the forums | — | — | the shelters' message boards; 書込み is "posts". 通信 between shelters is "calls" or "the line"; 通信がつながらない is "will not go through" (ms0054) | script | 2026-11-23 |
| T:chijo | term | 地上 | ちじょう | Chijō | the surface | — | — | the world above, as the people of the shelters call it; "up there" in loose speech (ms0054) | script | 2026-11-23 |
| T:technocrat | term | テクノ・クラート | テクノ・クラート | Tekuno Kurāto | the Technocrat | — | — | provisional. What B8F of Hatsudai Shelter is called: the Lab's floor, which governs the shelter's "thinking" (ms0056). The word names the floor in the one line that has it; it may also be meant for the people who work there | script | 2026-11-23 |
| T:monsu | term | モンス・コンピューター | モンス・コンピューター | Monsu Konpyūtā | a monster of a computer | — | — | Emi's word for the machine in the control computer room (ms0056) | script | 2026-11-23 |
| T:shikyu | term | 支給 | しきゅう | Shikyū | issue | — | — | weapons and gear given out by the armory: "issue", "issued". 支給枠 is "allowance", 携帯許可 "cleared to carry". In the staged hostage-taking 犯人 is "the culprit" and 憑依された "possessed" (ms0057) | script | 2026-11-23 |
| T:utage | term | 宴 | うたげ | Utage | feast | — | — | Murmur's word for the devouring of the heroine by the demon lords; 主賓 is "the guests of honor", 御賞味 "partake", 同化 "merge" (ms0058) | script | 2026-11-23 |
| T:pendant | term | ペンダント | ペンダント | Pendanto | pendant | — | — | the heroine's pendant, found in the blood of the control computer room by Newton or by the hero: "X's pendant" (ms0058) | script | 2026-11-23 |
| T:poisondragon | term | ポイズンドラゴン | ポイズンドラゴン | Poizundoragon | Poison Dragon | — | — | the boss demon set up for the entrance exam's practical test, whose data runs wild in the Virtual Dungeon; script only, not in the demon table (ms0059) | script | 2026-11-23 |
| T:kasohp | term | 仮想ＨＰ | かそうＨＰ | KasōＨＰ | virtual HP | — | — | a candidate's HP inside the Virtual Dungeon; 戦闘不能 there is "unable to fight", and the demon's 出現フラグ is its "appearance flag" (ms0059) | script | 2026-11-23 |
| T:shikenhoki | term | 試験放棄 | しけんほうき | Shikenhōki | forfeit the exam | — | — | turning back in the practical test; 棄権 is "withdraw", 減点 "points deducted" or "points lost" (ms0034, ms0059) | script | 2026-11-23 |
| T:aurasokutei | term | オーラ測定 | オーラそくてい | Ōrasokutei | aura reading | — | — | the check at the gate of the Resistance base: a person possessed by a demon shows an abnormal "aura level" (オーラ値, オーラの数値) (ms005a) | script | 2026-11-23 |
| T:hakaimae | term | 破壊前 | はかいまえ | Hakaimae | before the Cataclysm | — | — | short for 大破壊前, "before the Great Cataclysm" (ms0004); once "once" (ms0002) (ms005a) | script | 2026-11-23 |
| T:teisatsu | term | 偵察部隊 | ていさつぶたい | Teisatsubutai | scout unit | — | — | Sonoda and Kamikawa's unit of Pentagramma (ms005a) | script | 2026-11-23 |
| T:rojo | term | 篭城 | ろうじょう | Rōjō | holed up | — | — | of Bael in the Tocho: "holed up", "holing up"; 篭城戦 is "a siege" (ms0002, ms005a) | script | 2026-11-23 |
| T:sakusenkaigi | term | 作戦会議 | さくせんかいぎ | Sakusenkaigi | briefing | — | — | Watanabe's briefing for the liberation of the Shinjuku labor camp. The units: 爆破部隊 "demolition unit", 解放部隊 "liberation unit", 陽動部隊 "diversion unit" (the hero's), 突入部隊 "assault unit", 潜入部隊 "infiltration unit"; 管理者 is the camp's "overseer" (ms005b) | script | 2026-11-23 |
| T:sutegoma | term | 捨て駒 | すてごま | Sutegoma | sacrificial pawns | — | — | what the base's people, and then Kamikawa and Emi, call the Devil Busters' part in the operation (ms005a, ms005b) | script | 2026-11-23 |
| T:joseisenyo | term | 女性専用エリア | じょせいせんようエリア | Joseisen'yōeria | women-only area | — | — | part of the Resistance base; 女性用エリア is "the women's area", 女子宿舎 "the women's quarters" (ms005b) | script | 2026-11-23 |
| T:kagakuplant | term | 科学プラント | かがくプラント | Kagakupuranto | science plant | — | — | part of the Shinjuku labor camp, reached by the passage north of the pleasure quarter; another unit's assignment in the operation (ms005c) | script | 2026-11-23 |
| T:kyojuspace | term | 居住スペース | きょじゅうスペース | Kyojūsupēsu | living quarters | — | — | 悪魔の居住スペース in the labor camp: "the demons' living quarters" (ms005c) | script | 2026-11-23 |
| T:chigo | term | お稚児さん | おちごさん | Ochigosan | page boy | — | — | the disguise Nekomusume brings for Kamikawa: お稚児さんな服, お稚児服 "page-boy outfit"; a Baal Soldier's お稚児さん趣味 keeps the same level of euphemism: "go easy on the page boys" (ms005c) | script | 2026-11-23 |
| T:chikachushajo | term | 地下駐車場 | ちかちゅうしゃじょう | Chikachūshajō | underground parking lot | — | — | under the Tocho, where Watanabe orders the hero and Sonoda executed (ms005d) | script | 2026-11-23 |
| T:minaminoto | term | 南の塔 | みなみのとう | Minaminotō | south tower | — | — | the Tocho's south tower, with the women's rooms; Emi's room is on its 38F (ms005d) | script | 2026-11-23 |
| T:ranchiki | term | 乱痴気騒ぎ | らんちきさわぎ | Ranchikisawagi | wild party | — | — | the victory party in the Tocho after Bael's fall; お祭り騒ぎ is "the party" or "all this partying" (ms005d) | script | 2026-11-23 |
| T:yushasama | term | 勇者様 | ゆうしゃさま | Yūshasama | brave hero | — | — | what women in the south tower call the hero, teasing; 英雄さん is "Mr. Hero" (ms005a to ms005d) | script | 2026-11-23 |
| T:locket | term | ロケット | ロケット | Roketto | locket | — | — | the hero's locket with his sweetheart's picture, which Rui has seen (ms005f) | script | 2026-11-23 |
| T:kikaishitsu | term | 機械室 | きかいしつ | Kikaishitsu | machine room | — | — | the machine room of a broken mechanical clock (仕掛け時計: "mechanical clock") where Kazumi and Mei hide (ms0060) | script | 2026-11-23 |
| SP:wolfman | term | 狼男 | おおかみおとこ | Ōkamiotoko | Wolfman | — | — | speaker tag of the sobbing wolfman in the machine room, which is Kazumi possessed; "wolfman" in narration. The demon itself is ワーウルフ: Werewolf (Atlus) (ms0060) | script | 2026-11-23 |
| SP:jiisan | term | 爺さん | じいさん | Jiisan | Old Man | — | — | generic tag: the old man at Togo Shrine who lectures on Admiral Togo and vanishes (ms0061); わし, じゃ: folksy, with contractions | script | 2026-11-23 |
| T:souhei | term | 僧兵 | そうへい | Sōhei | warrior monks | — | — | the armed monks of Gokokuji, burned to death with it (ms0061) | script | 2026-11-23 |
| T:jigokunohono | term | 地獄の炎 | じごくのほのお | Jigokunohonō | hellfire | — | — | Astarte's fire, which burned Gokokuji (ms0061) | script | 2026-11-23 |
| T:togo | term | 東郷 | とうごう | Tōgō | Admiral Togo | — | — | the old man's history at Togo Shrine: 東郷閣下 "Admiral Togo", 東郷さん "Togo-san"; 戦艦三笠 "the battleship Mikasa"; バルチック艦隊 "the Baltic Fleet"; 日露戦争 "the Russo-Japanese War"; 明治天皇 "the Meiji Emperor" (ms0061) | public sources | 2026-11-23 |
| T:rainbowbridge | term | レインボーブリッジ | レインボーブリッジ | Reinbōburijji | Rainbow Bridge | — | — | the bridge to Ariake, laid by Hiruko's people with their power of mind; later gone (ms0061) | public sources | 2026-11-23 |
| SP:wargoddess | term | 戦いの女神 | たたかいのめがみ | Tatakainomegami | War Goddess | — | — | speaker tag of the three demi-humans made in the image of war goddesses who keep the rules of the duel at the coliseum (ms0062); grave and formal, no contractions | script | 2026-11-23 |
| SP:song | term | ウタ | ウタ | Uta | Song | — | — | speaker tag of the song written in the monk's book at Kishimojin (ms0064) | script | 2026-11-23 |
| T:kagome | term | 加護目 | かごめ | Kagome | Kagome | — | — | 籠目 written with 加護 (divine protection): 加護目のウタ "the Kagome song" (the traditional かごめかごめ, with the game's own third line: 月夜の番に ツルとカメが出会った), 加護目のほこら "the Kagome Shrine", 加護目の紋 "the Kagome crest" (item Kagome Crest). By the same pond: ざくろのほこら "the Pomegranate Shrine", where カリテイモ "Kariteimo" (Hariti) is sealed; 鶴岩, 亀岩 "the Crane Rock", "the Turtle Rock" in the monk's words and 鶴石, 亀石 "the Crane Stone", "the Turtle Stone" in the narration (ms0064) | script | 2026-11-23 |
| T:akukan | term | 亜空間 | あくうかん | Akūkan | subspace | — | — | where Hariti is imprisoned, through the Pomegranate Shrine at Kishimojin (ms0064) | script | 2026-11-23 |
| T:vajra | term | 金剛杵 | こんごうしょ | Kongōsho | vajra | — | — | Hariti's カーラヴァジュラ: "Kala Vajra", received from マハカーラ: Mahakala; it can cross time and space (ms0064) | script | 2026-11-23 |
| T:bionoid | term | バイオノイド | バイオノイド | Baionoido | bionoid | — | — | the next form of cybernetics studied in Cyphre's laboratory: the living body strengthened or reshaped by a retrovirus instead of machine parts (ms0065) | script | 2026-11-23 |
| T:junkya | term | ジャンク屋 | ジャンクや | Jankuya | junk dealer | — | — | the man who sells Hayasaka's uniform (ms0061) and picks his goods from the garbage dump (ゴミ捨て場) of Millennium General Hospital (ms0066); tag 男性: Man; rough speech | script | 2026-11-23 |
| T:hunter | term | 伝説の狩人 | — | — | the hunter of legend | — | — | the hero's part in the Ishtar myth (Gabriel calls him a hunter god, ms0006); Shizuna fears Kazusa will share the hunter's fate (ms0067); in Kazusa's account the hunter chosen by Inanna who slew the dragon Illuyanka (ms0068) | script | 2026-11-23 |
| T:inanna | term | イナンナ | イナンナ | Inanna | Inanna | — | — | an earlier life of Ishtar, in Kazusa's account (ms0068) | script | 2026-11-23 |
| T:illuyanka | term | イルルヤンカシュ | イルルヤンカシュ | Iruruyankashu | Illuyanka | — | — | the dragon slain by the hunter of legend, in Kazusa's account (ms0068); the Hittite dragon | script | 2026-11-23 |

## Characters: party and main cast

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| CH:hero | character | 葛城 史人 | かつらぎ あやと | Katsuragi Ayato | Katsuragi Ayato | his name is printed by a name opcode with two forms (operands 07 and 08). 07 prints the family name and 08 the given name (`GetTextToken`, src/Script/scriptactor.c). Narration and his speaker tag: family name. Emi: family name + くん: -kun; Hayasaka and Sonoda: bare family name; Yamase: family name + くん, mocking; Nishino: bare given name; Kamikawa reads both off his card + さん: -san | silent protagonist: his only lines are reply choices (僕, polite to strangers). Narration names him and avoids a pronoun where it can | Family name first (style guide). 史人 is read Ayato (two Japanese sources), not Fumito. The object record still holds the development name 相馬雪彦; the program sets this one | src/Game/character.c | 2026-11-23 |
| CH:yuka | character | 橘 由宇香 | たちばな ゆうか | Tachibana Yūka | Tachibana Yuka | her name is printed by a name opcode (object 04fe; operand 08 prints the given name). She calls the hero by family name + くん: -kun (ms0003, a voice in a vision; speaker inferred) | 私; gentle, a little formal, no slang (わ, のよ); うふふ is "Hee hee". Her speaker tag is printed by a name opcode, so her rows start ":{/fast} " (ms000c). On a recorded message she gives her family name and speaks in polite forms | heroine, 16. Her father is a leading figure in Administration (管理部の重鎮); she lives apart from her elite-class family in the general residential area, and her mother is in Harajuku Shelter. She calls the two seniors 英美さん: Emi-san and 早坂さん: Hayasaka-san; Hayasaka calls her by family name + さん: -san (ms0027). The kana is yu-u-ka across two kanji; written Yuka. The object record holds the development name 内海笙子; her broken voice reaches the hero at the camp's exit, syllables split as in the Japanese: "...Danger... Ado...ni... Ground... Zero..." (ms006d) | src/Game/character.c | 2026-11-23 |
| CH:kiriko | character | 桐子 | きりこ | Kiriko | Kiriko | — | — | provisional: reading unverified (no public source found). The heroine's mother, speaker tag 桐子: Kiriko; the narration calls her the heroine's family name + の母親. In the temple of Mother Venus she shoots the hero (ms0067); in the Hammer of Ishtar (ms0068) Shizuna calls her 桐子さん: Kiriko-san; she has lost her memory and her reason, and was known by the pendant holograph projector she kept on her | script | 2026-11-23 |
| CH:rui | character | 飛鳥 泪 | あすか るい | Asuka Rui | Asuka Rui | Sonoda calls her 泪 (bare given name): Rui | 私, sometimes あたし; you: あなた, 君. Plain, cool, rarely polite. Calls Sonoda 園田君: Sonoda-kun, and the hero by his bare given name (name opcode, operand 08; ms0005) | second heroine. Leaves the party in Abaddon's ritual room, refusing to help gather the heroine's parts (ms0013); she comes back at Millennium, after Sanshiro has left, and asks to stay at the hero's side (ms0024). She is Astarte (CH:astarte): she guides the raid on Bael's Castle for the heroine's head, where she says あたし and アタシ and speaks sharply (あんたバカぁ), and before the last door she makes the hero choose between her and the heroine (ms002b); she speaks of the age when she was "wholly one" and calls him 私の愛しい狩人: "my beloved hunter" (ms002e); in Yoyogi she brings food to the hero's cell; Sonoda calls her あんな少女: "a girl like that" (ms005f); calls Kazumi カズミさん: Kazumi-san, and 貴方, あなた: you (ms0060); at the coliseum she calls the hero family name + 君: -kun, and is cold about Sonoda's death (ms0062) | src/Game/character.c; speaker tag 泪 | 2026-11-23 |
| CH:nishino | character | 西野 義雄 | にしの よしお | Nishino Yoshio | Nishino Yoshio | 隊長: Captain; 西野隊長: Captain Nishino (rank translated, style guide); Sanshiro says 西野さん: Nishino-san. He himself calls the hero's father, his old captain, family name + 隊長: Captain + family name, and the hero as a child given name + 君: -kun (ms0014) | 私; you: 君, お前. Plain commanding speech, almost no polite endings. Calls subordinates by bare surname (早坂, 桐島, 山瀬), now and then 桐島君: Kirishima-kun; at home he calls the hero by bare given name and the heroine by bare family name or family name + 君: -kun (ms0029) | captain of Devil Buster Unit 2; father figure to the hero. Reborn as the demon Marduk, guardian of the Yaesu orphans (ms0010): speaker tags 悪魔 (Demon), then マルドゥーク (Marduk); the speech is still Nishino's but dignified, with no contractions; laugh ハッハッハ: "Ha ha ha"; he calls the hero by bare given name. The orphans say マルドゥーク様: Marduk-sama; Yamase マルドゥークさん: Marduk-san; died when Astarte burned Gokokuji, after sending Sanshiro away with a spell; Sanshiro buried him there (ms0061) | src/Game/character.c; speaker tag 西野 | 2026-11-23 |
| CH:hayasaka | character | 早坂 達也 | はやさか たつや | Hayasaka Tatsuya | Hayasaka Tatsuya | Emi: 達也 (bare given name, they are lovers): Tatsuya; squad: 早坂: Hayasaka; Watanabe: 早坂君; Kamikawa: 早坂さん | 俺; you: お前. Rough, warm, casual: contractions, short words. Calls Emi 英美: Emi; Nishino 隊長: Captain | Devil Buster, Unit 2; a hard worker of low citizen class, older than the hero, whom he has known since childhood; off duty he says 西野さん: Nishino-san (ms0023); his Devil Buster uniform turns up with a peddler, who found it in the Millennium General Hospital dump (ms0061) | src/Game/character.c; speaker tag 早坂 | 2026-11-23 |
| CH:emi | character | 桐島 英美 | きりしま えみ | Kirishima Emi | Kirishima Emi | Hayasaka: 英美: Emi; Nishino and Yamase: 桐島: Kirishima; Kusaka: 桐島君; Sonoda: 桐島さん | あたし, sometimes 私; you: あなた. Casual and direct, feminine endings used lightly. Calls Hayasaka 達也: Tatsuya; Nishino 隊長: Captain; Watanabe 渡邊さん: Watanabe-san; the hero by family name + 君: -kun (sometimes くん, the same English; ms0013 0:11, ms0059); Sanshiro 三四郎君: Sanshiro-kun; Kusaka 先生 / 日下先生: Doctor / Dr. Kusaka. Says "he" of Newton | Devil Buster, Unit 2; mechanic and medic. Cast out of the Tocho as a spy, taken by Abaddon and freed by the hero, whom she then joins (ms0013). In Hatsudai she writes the squad's own Auto Mapping program, calls the heroine by given name + ちゃん: -chan, and has her parents in Harajuku Shelter (ms0025). One object record writes 恵美 (parity manifest). Calls Sonoda 園田くん: Sonoda-kun and Kamikawa 上河くん: Kamikawa-kun (ms005a) | src/Game/character.c; speaker tag 英美 | 2026-11-23 |
| CH:yamase | character | 山瀬 勇 | やませ いさむ | Yamase Isamu | Yamase Isamu | everyone: 山瀬: Yamase | 俺; you: お前. On the radio he is polite to the Captain and to the heroine (です, ます; ms001a). Slangy, sarcastic, drawling (やべぇ, パンピー): the loosest register of the squad, mild swearing. Calls Nishino 隊長: Captain; the hero by bare family name when he wants something (ms000c 0:2) and family name + 君: -kun in mockery (ms0010). オイラ: "yours truly"; お偉いさん: "the higher-ups" | Devil Buster, Unit 2, its longest-serving member (一番の古株, ms0028); betrays the squad; in the Yoyogi Labor Camp he works for the demons: Dantalian-sama, Baal Zephon-sama (ms005f); betrays the escape from the Yoyogi Labor Camp, leads Baal Zephon to the party and runs when he dies (ms006c) | src/Game/character.c; speaker tag 山瀬 | 2026-11-23 |
| CH:newton | character | ニュートン | ニュートン | Nyūton | Newton | — | barks and growls only (Rrrr, Grrr, Woof, Arf, Awooo, Bow-wow; whimper: Whine...). Narration and Emi say he / his; Dantalian and Kusaka say "it" | Emi's combat companion animal (T:companion): a dog, called a robot dog in public sources; he carries a life-saving unit. Missing after Hatsudai, he is found as a wreck on the platform of the phantom Shinbashi Station; ニュートンの残骸 is "Newton's remains" (ms0026) | src/Game/character.c; speaker tag ニュートン | 2026-11-23 |
| CH:sonoda | character | 園田 哲也 | そのだ てつや | Sonoda Tetsuya | Sonoda Tetsuya | Rui and Kazumi: 園田君: Sonoda-kun; Kamikawa: 園田さん: Sonoda-san; Watanabe: 園田 (bare) | 俺; you: 君, and 貴様 to enemies. Hot-blooded and straight. Calls Rui by her given name, 上河君, カズミ君, 桐島さん | former Devil Buster of Harajuku Shelter; killed by demons at the Shinjuku Ground Zero coliseum while the hero fights Adonis, his heart torn out; buried at Kishimojin, or left (ms0062); the monk of Kishimojin is an old friend who calls him 哲也: Tetsuya; buried there (ms0064) | src/Game/character.c; speaker tag 園田 | 2026-11-23 |
| CH:kamikawa | character | 上河 公輝 | かみかわ こうき | Kamikawa Kōki | Kamikawa Koki | Sonoda and Watanabe: 上河君: Kamikawa-kun | 僕; often polite (です/ます in about four lines of ten): gentle, complete sentences. Calls his seniors 園田さん, 早坂さん, and the hero family name + さん: -san | former Devil Buster of Harajuku Shelter | src/Game/character.c; speaker tag 上河 | 2026-11-23 |
| CH:sanshiro | character | 相馬 三四郎 | そうま さんしろう | Sōma Sanshirō | Soma Sanshiro | — | 俺; plain, now and then polite. Calls Nishino 西野さん: Nishino-san | one-armed wanderer looking for his brother (in ms0019 he says he is looking for the friends he traveled with before the Great Cataclysm). Tagged 男性, Man, until he gives his name in Akihabara, where he tells of Nishino's death, hands over Nishino's card and joins the party (ms0019); he leaves it at the way out of Ueno Temple to follow a lead on Kyoko (ms0020); calls on his demon Tsuchigumo (N:object:p20e5) to clear rubble; tells how Nishino died at Gokokuji and was buried there by him (ms0061) | src/Game/character.c; speaker tags 三四郎 and, in ms0014, 相馬三四郎: Soma Sanshiro | 2026-11-23 |
| CH:kazumi | character | 山田 カズミ | やまだ カズミ | Yamada Kazumi | Yamada Kazumi | Sonoda: カズミ, カズミ君; Mei: カズミ (bare): Kazumi, and お兄ちゃん, カズミお兄ちゃん: Onii-chan, Kazumi-oniichan (ms000e); Dr. Hirasawa: カズミ君 | 俺; you: お前, 君. Blunt, never polite. Calls Hirasawa 平沢博士, 博士: Dr. Hirasawa, the doctor | a man (the program sets him male); lives with his sick sister Mei; found in Alice's palace, kept there as her "Prince" while he looks for her on Dr. Hirasawa's behalf (ms0032); possessed since childhood by a dying Werewolf (ワーウルフ) he met in the ruins: at the full moon its mind takes over (speaker tag 狼男: Wolfman) and he has raided the living quarters in My Citee; he beats its mind, keeps its powers and leaves on a journey with Mei (ms0060); in the Prince Hotel after Alice's death (ms0069) he treats Sanshiro, says Alice too was a demi-human whose mind made the hotel's world of illusion, and carries her body back to Dr. Hirasawa; calls the hero family name + 君: -kun | src/Game/character.c; speaker tag カズミ (男性, Man, before he is named) | 2026-11-23 |
| CH:mei | character | メイ | メイ | Mei | Mei | Sonoda and Rui: メイちゃん: Mei-chan; Kazumi: メイ (bare) | child's plain speech: simple words, "I" (she says メイ for herself; kept once, ms000e 0:10 2935, where the narration learns her name from it). Calls her brother お兄ちゃん: Onii-chan, カズミお兄ちゃん: Kazumi-oniichan, and カズミ: Kazumi. Calls the hero and Sonoda お兄ちゃん: Onii-chan (after the name: -oniichan), Rui お姉ちゃん: Onee-chan; Dr. Hirasawa 平沢おじいちゃん: Hirasawa-ojiichan; 時計兎さん: Clock Rabbit-san (ms0011). Others say "your brother". Giggle クスクス: "Tee hee hee!"; cough: "Koff" | Kazumi's younger sister; has asthma attacks (喘息); calls the party お兄ちゃん達: "Onii-chan, all of you" (ms000e, ms0060) | speaker tag メイ | 2026-11-23 |
| CH:tachikawa | character | 立川 惣厳 | たちかわ そうげん | Tachikawa Sōgen | Tachikawa Sogen | — | — | provisional. Cut character still in the program; reading unverified | src/Game/character.c | 2026-11-23 |

## Characters: supporting cast

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| CH:watanabe | character | 渡邊 伸明 | わたなべ のぶあき | Watanabe Nobuaki | Watanabe Nobuaki | Emi: 渡邊さん: Watanabe-san | 私, 我々; you: 君. A leader's plain speech, no polite endings. Calls 早坂君, 上河君; Sonoda bare. A few lines use 汝 (he is Baal Hadad in disguise): those go formal and uncontracted | leader of Pentagramma; in ms005d he condemns the hero and Sonoda to death: お前達, 貴様ら, and the full names by opcode | speaker tag 渡邊; as Baal Hadad the tag is バールハザド (ms0014, a slip for バールハダド): Baal Hadad | 2026-11-23 |
| CH:hirasawa | character | 平沢博士 | ひらさわ はかせ | Hirasawa Hakase | Dr. Hirasawa | 平沢博士: Dr. Hirasawa (profession translated); 博士 as address: Doctor; Mei: 平沢おじいちゃん: Hirasawa-ojiichan | わし; you: 君. Old professor: fussy, lecturing, dated turns of phrase, used sparingly | authority on artificial humans (demi-humans); the "out-there" professor and mad scientist of rumor (T:kichigai). Full name 平沢晋: Hirasawa Susumu (provisional: both readings unverified). Took Mei in; built Alice in his granddaughter's likeness | speaker tags 学者 (Scholar) until he is named, then 平沢博士 (ms0011) | 2026-11-23 |
| CH:kusaka | character | 日下 章人 | くさか あきと | Kusaka Akito | Kusaka Akito | his nurses and Emi: 日下先生: Dr. Kusaka; to his face 先生: Doctor | 私; you: 君. Never polite: a senior doctor's flat authority (たまえ), no contractions. Calls Emi 桐島君: Kirishima-kun; adds 君 to the hero's and the heroine's names: -kun; Dr. Hirasawa is 教授 / 恩師: the professor / my old teacher. Says "it" of Newton | provisional reading. Doctor at Ichigaya Shelter | speaker tag 日下 | 2026-11-23 |
| CH:cyphre | character | ルイ・サイファー | ルイ・サイファー | Rui Saifā | Louis Cyphre | — | 私; you: 君. Smooth and detached | Atlus spelling. Speaker tag サイファー: Cyphre; ルイサイファー博士: Dr. Louis Cyphre, administrator of the mutants' science laboratory under the Kanda underground mall (ms0065): courteous and condescending (君, たまえ, のだよ), formal, no contractions. Reads the hero at a glance and sells the Personal Bio-Tank for 18,000 Macca | speaker tag サイファー | 2026-11-23 |
| CH:shizuna | character | 角生 静那 | つのお しずな | Tsunō Shizuna | Tsunoo Shizuna | — | 私; you: あなた. Polite and composed | provisional: reading of 角生 unverified. Head of Mother Venus. Speaker tag 静那: Shizuna; in the temple of Mother Venus (ms0067) she says わたくし: polite and composed, no contractions; first tagged 高貴な女性: Noble Lady; calls the hero full name + 様: -sama. She had the Baal Soldiers attack the hero, and later calls on Athirat to kill him so that Kazusa will not share the hunter's fate | speaker tag 静那 | 2026-11-23 |
| CH:kazusa | character | 角生 かづさ | つのお かづさ | Tsunō Kazusa | Tsunoo Kazusa | — | 僕 and 我; you: あなた. Polite, with a ruler's distance | the Holy King of the Ishtar sects; a young man. Speaker tag かづさ: Kazusa; calls the hero family name + 君: -kun, and + さん: -san once he is no longer Holy King; calls Shizuna 母さん: Mother; plain speech when shaken (ms0067); in his quarters at the Hammer of Ishtar (ms0068) he says he was, in a past life, the hunter chosen by Inanna who slew the dragon Illuyanka. Sanshiro calls him まるで少年: "practically a boy"; his age is not stated (two rows of ms0068 are left out on purpose: parity manifest) | speaker tag かづさ | 2026-11-23 |
| CH:take | character | 岳 克美 | たけ かつみ | Take Katsumi | Take Katsumi | calls the hero by full name + さん: -san; by family name + 様: -sama when he has saved Shibuya. Her people call her 克美様, 岳克美様: Katsumi-sama, Take Katsumi-sama; the angels and Gabriel use her bare full name | 私; you: あなた. Polite in most lines | provisional: reading unverified. Leader of Shibuya and of Elseilam | speaker tag 岳克美 | 2026-11-23 |
| CH:jukai | character | 樹海 | じゅかい | Jukai | Jukai | — | 私, 拙僧 ("this humble monk"); you: 貴方. An old-fashioned monk (ですな, ましょう, 申す): courteous, no contractions. Calls the hero family name + 殿: -dono | a monk sent to Chuu to hold back the demons; saved by the hero, he gives souls back to the five Fudo statues and then settles at Gokokuji Temple (ms0015). Reading unverified | speaker tags 樹海 and, before he gives his name, 僧: Monk (ms0015); object p200f | 2026-11-23 |
| CH:terasawa | character | 寺沢刑事 | てらさわ けいじ | Terasawa Keiji | Detective Terasawa | — | — | mentioned only. Reading unverified | public sources | 2026-11-23 |
| CH:stephen | character | スティーヴン博士 | — | — | Dr. Stephen | — | — | Atlus spelling (SMT IV); named in the lecture on the Arm Terminal (ms001e, ms0028) | public sources | 2026-11-23 |
| CH:zowy | character | ゾウイ（ＺＯＷＹ） | ゾウイ（ＺＯＷＹ） | Zoui（ＺＯＷＹ） | Zowy | — | cat sounds only: "Meow", "purr" (ms0014) | the hero's toy cat robot (ネコ型ロボット: "cat robot"); also his password, "ZOWY-THE-KITTY" (ms0022, where the toy is a ロボット猫: "robot cat") | public sources; speaker tag ゾウイ (ms0014) | 2026-11-23 |
| CH:josephine | character | ジョセフィーヌ | ジョセフィーヌ | Josefīnu | Josephine | her customers: ジョセフィーヌ (bare) | 私; you: 貴方, ボウヤ: little boy. Languid and sure of herself | the most sought-after demon woman of the Grand Pleasure Quarter (ms0008 0:35) | public sources; speaker tag ジョセフィーヌ | 2026-11-23 |
| CH:wendy | character | ウエンディー | ウエンディー | Uendī | Wendy | — | 私; ボウヤ: little boy. Brisk and bossy | demon woman of the Grand Pleasure Quarter; enters men's dreams for MAG | speaker tag ウエンディー | 2026-11-23 |
| CH:belinda | character | ベリンダ | ベリンダ | Berinda | Belinda | — | あたしぃー: a drawl. Calls Ipos イポス様: Ipos-sama; Bael バエル様: Bael-sama | demon woman of the Grand Pleasure Quarter | speaker tag ベリンダ | 2026-11-23 |
| CH:navi | character | ナヴィ | ナヴィ | Navi | Navi | — | 私; お兄さん: mister. Cute and pouty, stretched words | provisional spelling. Demon woman of the Grand Pleasure Quarter | speaker tag ナヴィ | 2026-11-23 |
| CH:sara | character | サラ | サラ | Sara | Sara | — | — | provisional spelling (Sarah is as likely). Demon woman of the Grand Pleasure Quarter | speaker tag サラ | 2026-11-23 |
| CH:melanie | character | メラニー | メラニー | Meranī | Melanie | — | あたし; お兄さん: mister. Cute, stretched words | demon woman of the Grand Pleasure Quarter | speaker tag メラニー | 2026-11-23 |
| CH:kiara | character | キアラ | キアラ | Kiara | Kiara | — | — | provisional spelling (Chiara is as likely). Demon woman of the Grand Pleasure Quarter | speaker tag キアラ | 2026-11-23 |
| CH:miranda | character | ミランダ | ミランダ | Miranda | Miranda | — | 私; you: アナタ. Cool and unhurried | demon woman of the Grand Pleasure Quarter | speaker tag ミランダ | 2026-11-23 |
| CH:mia | character | ミア | ミア | Mia | Mia | — | あたし. Vain and cheerful | demon woman of the Grand Pleasure Quarter | speaker tag ミア | 2026-11-23 |
| CH:sherry | character | シェリー | シェリー | Sherī | Sherry | — | 私; ボウヤ: little boy. Haughty | provisional spelling (Shelley is as likely). Demon woman of the Grand Pleasure Quarter | speaker tag シェリー | 2026-11-23 |
| CH:nekomusume | character | 猫娘 | ねこむすめ | Nekomusume | Nekomusume | Barbara calls her 姐さん: Nee-san (kept, style guide) | あたし; you: あなた, 君. Casual; humble to Dantalian (ございません). Emi and Kamikawa call her 猫娘さん: Nekomusume-san; Sonoda says 悪魔人の娘: the half-demon girl | a half-demon of Pentagramma; name kept in Japanese; Watanabe calls her Pentagramma's contact inside the labor camp (内通者) (ms005b) | speaker tag 猫娘 | 2026-11-23 |
| CH:barbara | character | バーバラ | バーバラ | Bābara | Barbara | the quarter's half-demons: バーバラお姉様: Barbara-oneesama; Linda the same | 私; you: 貴方, アナタ. Warm and teasing, feminine endings (わ, かしら). Calls the hero ボーヤ: little boy, and by given name + くん: -kun; Nekomusume 姐さん: Nee-san | a half-demon: the prostitute who is the party's cover in the labor camp's pleasure quarter, sent by Nekomusume; she revives and heals them with a small vial (ms005c) | speaker tag バーバラ; object p200c | 2026-11-23 |
| CH:yoshino | character | 吉野姫 | よしのひめ | Yoshinohime | Yoshino-hime | — | polite and calm (です, ます, のです): no contractions; you: 貴方 | a yokai child of Ohana Yashiki, who guides the hero's dive into his own mind (ms0014, ms0021). Humans call her 座敷童子: a zashiki-warashi; she gives the hero the Kagome Crest; -hime kept as an honorific | speaker tag 吉野姫 | 2026-11-23 |
| CH:yamamoto | character | 山本医師 | やまもと いし | Yamamoto Ishi | Dr. Yamamoto | — | — | reading unverified; the doctor at Millennium General Hospital who treated Hayasaka and sold his body to the corpse collectors; found out by Emi and Sanshiro, then dismissed (ms0066). 私, 君: a senior doctor's plain authority, no contractions. Also 山本先生: Dr. Yamamoto | public sources | 2026-11-23 |
| CH:miwa | character | ミワ | ミワ | Miwa | Miwa | a nurse's voice: ミワちゃん: Miwa-chan | — | the little girl in Millennium General Hospital who teases visitors with the last leaf (O. Henry); tag 女の子: Little Girl (ms0066) | script | 2026-11-23 |
| CH:kyoko | character | キョウコ | キョウコ | Kyouko | Kyoko | — | — | the companion Sanshiro was parted from long ago; he lets her name slip once (ms0020); a woman in a Yoyogi cell who has lost her mind calls herself キョウコ and takes the hero for her father (パパ: Daddy); the script does not say she is the same Kyoko (ms005f) | public sources | 2026-11-23 |
| CH:kojiro | character | 相馬 小次郎 | そうま こじろう | Sōma Kojirō | Soma Kojiro | — | — | Sanshiro's elder brother; mentioned only. Okuninushi calls him Lord Masakado reborn (将門公の転生体), who struck down Ose long ago (ms000f) | public sources | 2026-11-23 |
| CH:ose | character | オセ | オセ | Ose | Ose | — | 私; you: 君, and 貴様 when he turns. Urbane and cold (かね, だがね): polished, no contractions. Laugh フフフ / ふふふ: "Heh heh...". Pronoun: he | a President of Hell fallen into Yomi, holder of the Kusanagi Sword (N:object:p2175); freed from Yomi, he offers his help against Bael and flies off toward Ikebukuro (ms0061); in Ikebukuro he joins the party for the battle with Baal, if there is room (ms0063) | speaker tag オセ (ms000f) | 2026-11-23 |
| CH:okuninushi | character | 大国主 | おおくにぬし | Ōkuninushi | Okuninushi | Hatsuseo-no-Mikoto: 大国主様: Okuninushi-sama | わし; you: お主, 貴様 when angered. An old lord (じゃ, のう): a little dated, courteous to guests (お客人: "honored guests"), no contractions | lord of the Kunitsukami in Yomi (N:object:p2033). First heard under the tag 声 (Voice) | speaker tag 大国主 (ms000f) | 2026-11-23 |
| CH:hatsuseo | character | ハツセオノミコト | ハツセオノミコト | Hatsuseonomikoto | Hatsuseo-no-Mikoto | — | 私; you: お主, 貴様 to a suspect. A stern warrior god (せぬ, 相違ない, いざ尋常に勝負): formal, no contractions; polite once he sees the Yata Mirror | the Kunitsukami who guards the way into Yomi (N:object:p2038; provisional spelling). Tag 国津神 until he names himself | speaker tags 国津神, ハツセオノミコト (ms000f) | 2026-11-23 |
| CH:hiruko | character | ヒルコ | ヒルコ | Hiruko | Hiruko | — | 吾; you: 汝, and at Ariake そなた with じゃ (ms0012). Classical Japanese (なれど, いらじ, べし): lofty, no contractions, no thou | the leech-child of myth: an eerie infant who becomes a radiant child of the sun; lord of Ariake, its Kunitsukami and its mutants, and holder of the Yasakani Magatama; killed by Decarabia's bomb (ms0012). ヒルコ様: Hiruko-sama. Pronoun: he | speaker tag ヒルコ (ms000f, ms0012) | 2026-11-23 |
| CH:yomotsushikome | character | 黄泉醜女 | よもつしこめ | Yomotsushikome | Yomotsu-Shikome | — | わらわ; you: そなた. Ancient and imperious (かえ, かや, じゃ, ぞ): no contractions, an inverted sentence now and then | the hag who guards Yomotsu Hirasaka (N:object:p20d5) | speaker tag 黄泉醜女 (ms000f) | 2026-11-23 |
| CH:masakado | character | 将門公 | まさかどこう | Masakadokō | Lord Masakado | — | — | Taira no Masakado; mentioned only (ms000f) | script | 2026-11-23 |
| CH:sakuya | character | コノハナサクヤ姫 | — | — | Konohana Sakuya-hime | — | — | the blossom princess of myth; 姫 kept as a suffix (guide 2.1); mentioned only (ms000f) | script | 2026-11-23 |
| CH:izanagi | character | イザナギ神 | — | — | the god Izanagi | — | — | mentioned only: the last of the living to come to Yomotsu Hirasaka (ms000f) | script | 2026-11-23 |
| CH:lamashtu | character | ラマシュトゥ | ラマシュトゥ | Ramashutu | Lamashtu | — | 私; you: お前, そなた. Haughty and arch (よの, おし, ましょう): no contractions. Laughs ホーホッホッホ / ほほほ: "Oh ho ho", フフフ: "Heh heh heh". 私の可愛いアドニス: "my darling Adonis" | a Mesopotamian demoness who dotes on Adonis; summoned by Yamase, she seals Marduk in the Lapis Sigil tablet (N:object:p20cf); once written ラマシュトウ (ms0061 0:10 390); watches the duel from the seats of honor; as 声: Voice she stops the hero's finishing blow with lightning and takes Adonis away (ms0062) | speaker tag ラマシュトゥ (ms0010) | 2026-11-23 |
| CH:eita | character | 英多 | えいた | Eita | Eita | small children: 英多兄ちゃん, 英多兄ちゃ: Eita-niichan, Eita-niicha; the older boys: 英多のヤツ | 俺; you: あんた. A tough boy: short, direct, contractions. Calls Marduk マルドゥーク様: Marduk-sama | leader of the Yaesu orphans, named by Marduk. provisional: reading unverified (read to match 知多, Chita) | speaker tag 英多 (ms0010) | 2026-11-23 |
| CH:alice | character | アリス | アリス | Arisu | Alice | — | a storybook little girl: bright questions, girlish endings (かしら, わね) | the Deminoid Dr. Hirasawa built in his granddaughter's likeness; lost, fought at the Prince Hotel (ms000a), then repaired (N:object:p20f8). In her palace she keeps Kazumi as 王子様: "the Prince", "my Prince"; her servants say アリス様: Alice-sama; she calls the hero's party お兄ちゃん: Onii-chan; where she says アリス for herself the English keeps "Alice"; when Kazumi is taken away she turns into a grown woman and attacks (ms0032); her lifespan runs out, as do those of the hotel's demi-humans; her room can become the party's base (ms0069) | speaker tag アリス (ms0011); 少女, Girl, before she gives her name (ms0032) | 2026-11-23 |
| CH:takeminakata | character | タケミナカタ | タケミナカタ | Takeminakata | Take-Minakata | mutants: タケミナカタ様: Take-Minakata-sama | 私; you: 御主, そなた, and 貴様 to a demon. A warrior god (くだされ, ぬ, であろう): formal, no contractions. Calls the hero family name + 殿: -dono; ヤマトタケル命: Yamato-Takeru-no-Mikoto; ヒルコ様: Hiruko-sama. Laugh はっはっは: "Ha ha ha" | champion of Ariake's arena; leads the Kunitsukami after Hiruko's death (N:object:p2037) | speaker tag タケミナカタ (ms0012) | 2026-11-23 |
| CH:yamatotakeru | character | ヤマトタケル | ヤマトタケル | Yamatotakeru | Yamato-Takeru | Take-Minakata: ヤマトタケル命: Yamato-Takeru-no-Mikoto | 私; formal and loyal, no contractions. Calls the hero full name + 殿: -dono; アマテラス大御神様: Amaterasu-Omikami-sama | envoy of the Amatsukami who travels with the hero (N:object:p2034) | speaker tag ヤマトタケル (ms0012) | 2026-11-23 |
| CH:decarabia | character | デカラビア | デカラビア | Dekarabia | Decarabia | — | 私; you: 貴方がた. Smooth, polite and sneering (です, ます, でしてね): no contractions; plain and curt when he speaks to himself (ms0015). Pronoun: he | a demon, master of magic circles, who bombs Hiruko inside Ariake's barrier (ms0012) and falls on the way to Chuu, giving up the heroine's left leg (ms0015); the same fight and lines also stand in Ginza (ms0026) (N:object:p2071) | speaker tag デカラビア (ms0012, ms0015; his first line there is tagged 声) | 2026-11-23 |
| CH:shutendoji | character | 酒呑童子 | しゅてんどうじ | Shutendōji | Shuten Doji | — | rough and scornful (ぞ, お前); laugh ククク: "Heh heh heh" | an arena champion at Ariake and guard of Hiruko's chambers (N:object:p20dc). The same name, written 酒天童子, is a yokai of the haunted house at Ohana Yashiki: わし, 貴様; no contractions (ms0021) | speaker tag 酒呑童子 (ms0012) | 2026-11-23 |
| CH:whiteserpent | character | 白蛇 | はくじゃ | Hakuja | White Serpent | — | terse | an arena champion at Ariake (N:object:p2054) | speaker tag 白蛇 (ms0012) | 2026-11-23 |
| CH:amaterasu | character | アマテラス大御神 | アマテラスおおみかみ | Amaterasuōmikami | Amaterasu-Omikami | Yamato-Takeru: アマテラス大御神様: Amaterasu-Omikami-sama; bare アマテラス: Amaterasu | わらわ, 我ら; you: お主. An ancient great lady (じゃ, ぞえ, おる): lofty, no contractions, no thou. Calls the hero by his full name | chief of the Amatsukami in Takamagahara, cut off from the world of the living by the rock door. She thanks the hero with the spell Tokoto no Kajiri and asks him to carry her offer of peace to the Kunitsukami (ms0015; the offer is argued in ms0012). Pronoun: she (N:object:p2027) | speaker tag アマテラス (ms0015) | 2026-11-23 |
| CH:abaddon | character | アバドン | アバドン | Abadon | Abaddon | — | 儂; you: 貴様, and お前 to Rui, whom he knows. Old, grand and cruel (ぞ, ぬ, であろう): formal, no contractions. アドニスめ: "that whelp Adonis" | a demon lord who tortures captives in his blood rite. He ate the heroine's left arm, which comes out of his body when he dies; his last words leave a name unsaid: "one who has the backing of..." (N:object:p2076); said to rule Ikebukuro; watches the duel from the seats of honor (ms0062) | speaker tag アバドン (ms0013) | 2026-11-23 |
| CH:uzume | character | ウズメ | ウズメ | Uzume | Uzume | — | 私; you: 貴方, 貴方達. Casual and feminine (わ, のよ, なさいな): contractions | an Amatsukami, the dancer Ame-no-Uzume, caught by Abaddon when Takamagahara was sealed and made to dance at his rites; the hero can free her. The object record writes アメノウズメ: Ame-no-Uzume (N:object:p202d) | speaker tag ウズメ (ms0013) | 2026-11-23 |
| CH:mom | character | 母さん | かあさん | Kāsan | Mom | the hero: 母さん: Mom (the speaker tag) | calls herself 母さん: Mom. Gentle and warm (わよ, のよ, でしょ); polite to other parents. Calls the hero by his given name and お前 | the hero's mother, killed by a demon in the shelter when he was a child; heard only in his memories (ms0014). 母親 as a tag elsewhere is "Mother" | speaker tag 母さん (ms0014) | 2026-11-23 |
| CH:dad | character | 父さん | とうさん | Tōsan | Dad | Nishino: family name + 隊長: Captain + family name | calls himself 父さん: Dad. Warm and plain (ぞ, だよ). Calls the hero by his given name and お前 | the hero's father, a Devil Buster captain who died shielding Nishino; heard only in the hero's memories (ms0014). 父親 as a tag elsewhere is "Father" | speaker tag 父さん (ms0014) | 2026-11-23 |
| CH:hagito | character | 萩人 | はぎと | Hagito | Hagito | — | — | given name of the hero's late father (the family name is the hero's): captain of the unit in which Nishino once served; he died letting his men get away when the hero was 10, and the hero wears his DB Blouson. The man behind the tag 父さん (CH:dad). Reading unverified: provisional (ms0017) | script | 2026-11-23 |
| CH:miri | character | 美莉 | みり | Miri | Miri | — | — | the heroine's half-sister, found dead in the Farm's tree area with all her blood drained and no wound; mentioned in ms0014; she appears in the opening doors of the direct elevator, holding the torn-off arm of her mother Karin (ms001d); Hayasaka reports her death to the hero and calls her by family name and 美莉ちゃん: "Miri-chan" after the family name (ms0022); on the day of her funeral (お葬式, 葬儀) the seniors say 美莉ちゃん: Miri-chan and the heroine 美莉: Miri (ms0027). provisional: reading unverified | script | 2026-11-23 |
| CH:karin | character | 可燐 | かりん | Karin | Karin | the heroine: 可燐さん: Karin-san | — | Miri's mother, the woman the heroine's father was seeing before his divorce (ms0055). In ms001d only her ring is seen, on a torn-off arm. Reading unverified: provisional; at Miri's funeral she is polite and cold to the heroine, calls her by given name + さん: -san, and sends her away (ms0059) | script | 2026-11-23 |
| CH:tammuz | character | タムズ | タムズ | Tamuzu | Tammuz | — | you: 貴様ら. Stern and formal (ぬ, のでな): no contractions | a demon who bars the way to Chuu (N:object:p2098); absorbed by Baal, he speaks once more from inside Baal's mind in an ending (ms002c) | speaker tag タムズ (ms0015) | 2026-11-23 |
| CH:baalhadad | character | バールハダド | バールハダド | Bāruhadado | Baal Hadad | — | 私; you: 貴様. Grand and mocking: formal, no contractions. Calls himself バールハダド様: "the great Baal Hadad"; Adonis アドニスめ: "that whelp Adonis"; the hero こわっぱ: "stripling", ガキ: "brat". Laughs はっはっは: "Ha ha ha", ふふふ: "Heh heh heh" | a soul fragment of Bael and the true self of Watanabe (CH:watanabe); leads the demon army in Chuu and falls there (ms0015) (N:object:p2021) | speaker tag バールハダド (ms0015; written バールハザド once, in ms0014) | 2026-11-23 |
| CH:ithaqua | character | イトハカ | イトハカ | Itohaka | Ithaqua | — | noise only, with broken words in it | a misshapen demon that appears when Tammuz falls (N:object:p2198) | speaker tag イトハカ (ms0015) | 2026-11-23 |
| CH:phanuel | character | ファニエル | ファニエル | Fanieru | Phanuel | residents: ファニエル様: Phanuel-sama | 私; you: 貴方, 貴方がた; the hero is 人の子: child of man, or full name + 殿: -dono. Polite and solemn (です, ます, のです): no contractions | an angel who guards a shelter against Aim, against the will of the other angels (兄弟達: my brethren); appears as a vision. Sex not shown: no pronoun is used for Phanuel (ms0018); a half-demon in Ikebukuro garbles the name as ファニ‥‥‥何とか: "Phani... something" (ms0063) | script | 2026-11-23 |
| CH:aim | character | アイム | アイム | Aimu | Aim | Phanuel: 奴: him | 私; you: お前達, 貴様ら. Haughty and cruel (よかろう, ことだな): no contractions | a demon of fire sent into the shelter through D.D.M.; calls Phanuel 腐れ天使: "that rotten angel" (ms0018). AIM.BIN is the file the hero's terminal mails to Ochanomizu Shelter by itself (ms0022) | script | 2026-11-23 |
| CH:nosaka | character | 野坂 稔 | のさか みのる | Nosaka Minoru | Nosaka Minoru | — | commanding and brief on the radio | captain of Devil Buster Unit 1; first tagged ＤＢ男性隊員 (Male DB Member), then 野坂: Nosaka. Reading unverified: provisional (ms001a) | script | 2026-11-23 |
| CH:kanetsugu | character | 兼嗣 | かねつぐ | Kanetsugu | Kanetsugu | — | — | Yuka's father; with the family name, Tachibana Kanetsugu. Nishino's superior officer, and so the hero's (ms0017). The squad calls him family name + 上官: Officer + family name; his daughter says 御父様: Father. An officer who panics and begs for help over the Arm Terminal (ms001b). Reading unverified He speaks without contractions and calls Nishino 西野君: Nishino-kun; Nishino answers him as "sir" (ms0058). At Miri's funeral he drives the heroine and the hero away (ms0059) | speaker tag 兼嗣 | 2026-11-23 |
| CH:yoko | character | 陽子 | ようこ | Yōko | Yoko | — | — | Nishino's wife; Emi calls her おばさん and the heroine おばさま: Auntie (ms0019, ms001b). She calls her husband 貴方: Dear, and speaks of him as うちの人: my husband; the hero is given name + くん or 君: -kun, the heroine given name + ちゃん: -chan, Emi 英美ちゃん: Emi-chan, Hayasaka 達也君: Tatsuya-kun, Yamase 山瀬君: Yamase-kun; of herself she says おばさん: Auntie. Gentle, womanly speech (わ, かしら), with contractions (ms0029). Reading unverified | speaker tag 陽子 | 2026-11-23 |
| CH:chita | character | 知多 | ちた | Chita | Chita | — | — | provisional. Nishino's son; he calls the hero family name + 兄ちゃん: -niichan (ms001b), and family name + お兄ちゃん or 御兄ちゃん: -oniichan; お兄ちゃん alone is Onii-chan, パパ Daddy, ママ Mommy (ms0029). Reading unverified The full tag 西野知多 is "Nishino Chita"; デビルバスターごっこ is "play Devil Busters" (ms0054) | speaker tag 知多 | 2026-11-23 |
| CH:masaru | character | 勝 | まさる | Masaru | Masaru | — | — | Hayasaka's father, who keeps the food store of Hatsudai Shelter. わし; bluff and plain, with contractions; calls the hero family name + くん: -kun, and Emi 英美ちゃん: Emi-chan. The tag 早坂の父＿勝 is "Hayasaka's Father, Masaru". Hayasaka calls him 親父: Dad, or "my old man" when speaking of him (ms001c). Reading unverified | speaker tag 早坂の父＿勝 | 2026-11-23 |
| CH:michie | character | 道恵 | みちえ | Michie | Michie | Hayasaka: おふくろ: Mom; the cook: 早坂さん: Hayasaka-san | brisk and motherly (わね, のよ). Calls the hero family name + くん: -kun, and Emi 英美ちゃん: Emi-chan | Hayasaka's mother, who runs the kitchen of Hatsudai Shelter. The tag 早坂の母＿道恵 is "Hayasaka's Mother, Michie". Reading unverified: provisional (ms001c) | speaker tag 早坂の母＿道恵 | 2026-11-23 |

## Characters: story demons with a voice

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| CH:dantalian | character | ダンタリオン | ダンタリオン | Dantarion | Dantalian | — | 私; you: 貴方. Humble and honorific forms throughout: an oily recruiter. No contractions, service phrases ("allow me", "I have come to"). In anger he also speaks in a woman's voice (お止め, わたくし, おぼえてらっしゃい): arch, still no contractions (ms000d). Pronoun: he | Atlus spelling (SMT IV); he guards the heroine's head in Bael's Castle and dies there (ms002b) | speaker tag ダンタリオン | 2026-11-23 |
| CH:ipos | character | イポス | イポス | Iposu | Ipos | his women: イポス様: Ipos-sama | 私; you: 貴様, お前. Lofty and sneering: formal, no contractions; ククク is "Heh heh heh". Calls the hero ガキ: brat; his minions 下僕: servants | rules the Grand Pleasure Quarter of Roppongi; took part in the fall of Hatsudai Shelter; holds the heroine's right leg. Object records N:object:p217a, p21ab | speaker tag イポス | 2026-11-23 |
| CH:murmur | character | ムールムール | ムールムール | Mūrumūru | Murmur | — | 私; you: あなた. Polite in about four lines of ten: courteous menace | the Goetic spirit Murmur: the bodiless demon that destroyed Harajuku Shelter, drawn out of a possessed squad member as white smoke in Hatsudai's squad room (ms001f); it arrives as the file MURMUR.BIN inside the "Demon Repulsion Program" (ms0022); on one route it guards the heroine's head in Bael's Castle (ms002b). No contractions; laughs フフフフフ: "Heh heh heh heh heh..."; calls the hero ぼうや "the boy" and Emi おじょうさん "the young lady" | speaker tag ムールムール | 2026-11-23 |
| CH:balberith | character | バルベリス | バルベリス | Baruberisu | Balberith | Baal Soldiers: バルベリス様: Balberith-sama | 私; you: 貴様, お前. Lofty: formal, no contractions; ふふふ is "Heh heh heh" | the demon who holds Ueno Temple for Bael, at the end of its labyrinth; beaten, it drops the party underground with a curse (ms0020). Object record N:object:p219c | speaker tag バルベリス | 2026-11-23 |
| CH:osaki | character | オサキ狐 | オサキぎつね | Osakigitsune | Osaki-Gitsune | — | わらわ; old-fashioned and haughty (じゃ, ぞえ, のう): no contractions | a yokai of the haunted house at Ohana Yashiki, guarding Yoshino-hime (ms0021). Object record N:object:p20a1 | speaker tag オサキ狐 | 2026-11-23 |
| CH:amanozako | character | 天逆神 | あまのざこ | Amanozako | Amanozako | — | オレ; you: 貴様, later お前. Rough and warm: contractions | a yokai of the haunted house (ms0021). Reading of 天逆神 unverified: provisional (N:object:p2149) | speaker tag 天逆神 | 2026-11-23 |
| CH:nue | character | 鵺＜ヌエ＞ | ぬえ | Nue | Nue | — | speaks in katakana: broken, terse English ("You strong... so I accept...") | a yokai of the haunted house (ms0021). The tag gives the kanji with its reading; the English tag is Nue | speaker tag 鵺＜ヌエ＞ | 2026-11-23 |
| CH:orthrus | character | オルトロス | オルトロス | Orutorosu | Orthrus | — | speaks in katakana: plain, stiff English with no contractions; ククク is "Heh heh heh" | a demon in a cell of the Yoyogi Labor Camp; mocks the initiated, and if a runaway frees him he gives an item instead of joining (ms006c) | speaker tag オルトロス; object p209b (Atlus) | 2026-11-23 |
| CH:tsuchigumo | character | ツチグモ | ツチグモ | Tsuchigumo | Tsuchigumo | — | ワシ; you: お前. An old man's voice (じゃ, のう, わい): folksy, with contractions; calls the hero 青年: young man | a demon in a cell of the Yoyogi Labor Camp, put there by Baal Zephon; if a runaway frees him he gives an item (ms006c) | speaker tag ツチグモ; object p20e5 (Atlus) | 2026-11-23 |
| CH:nekomata | character | 猫股 | ねこまた | Nekomata | Nekomata | — | 私; feminine and sharp (わよ, のよ): contractions | a yokai of the haunted house (ms0021). Atlus spelling of ネコマタ | speaker tag 猫股 | 2026-11-23 |
| CH:nurikabe | character | ぬりかべ | ぬりかべ | Nurikabe | Nurikabe | the younger calls the elder 兄者: "my brother" | わし; old-fashioned (じゃ, わい): no contractions | two brothers, yokai of the haunted house; the elder once fought beside a certain boy against wicked yokai and demons (ms0021) | speaker tag ぬりかべ | 2026-11-23 |
| CH:ushioni | character | 牛鬼 | うしおに | Ushioni | Ushi-Oni | — | few words | a yokai of the haunted house (ms0021) | speaker tag 牛鬼 | 2026-11-23 |
| CH:kuzunoha | character | 葛の葉 | くずのは | Kuzunoha | Kuzunoha | she and the Nurikabe say 吉野姫様: Yoshino-hime-sama | 私; calm and feminine: no contractions | the last guard before Yoshino-hime; she once bore a child to a man (ms0021) | speaker tag 葛の葉 | 2026-11-23 |
| CH:keukegen | character | ケウケゲン | ケウケゲン | Keukegen | Keukegen | — | rough and breezy (ぜ, かい) | the doorkeeper of the haunted house (ms0021) | speaker tag ケウケゲン | 2026-11-23 |
| CH:belphegor | character | ベルフェゴール | ベルフェゴール | Berufegōru | Belphegor | Berith: ベルフェゴール様: Belphegor-sama; Maitreya: the bare name | わし; you: 貴様, お前, and 貴方 in mock courtesy. As the High Priest (大司祭) courteous to Maitreya (マイトレーヤ様: Maitreya-sama). Lofty: no contractions; フフフフ is "Heh heh heh heh", ハッハッハッハッ "Ha ha ha ha" | Bael's agent, who rules Millennium from behind Maitreya as its High Priest and prophet and seeks the Three Sacred Treasures; killed in Maitreya's chamber (ms0024). Object record N:object:p219b | speaker tags 大司祭 and ベルフェゴール | 2026-11-23 |
| CH:priyankara | character | ピャンカラ | ピャンカラ | Pyankara | Priyankara | believers: マイトレーヤ様: Maitreya-sama | as Maitreya 私, saintly and polite; unmasked 我 ... なり, archaic; then 私 and 貴方 to the hero, once お前. No contractions | Millennium's savior Maitreya (マイトレーヤ): in truth the yaksha prince Priyankara, youngest son of Hariti, deceived by Belphegor. The Pomegranate Bell stops him and he hands over the Yata Mirror; in the party he sends stranded believers to safety by thought (ms0024). provisional: the name follows N:object:p2036; calls the hero family name + 殿: -dono, and Hariti 母上: Mother; joins the party if there is room (ms0064) | speaker tags マイトレーヤ and ピャンカラ | 2026-11-23 |
| CH:berith | character | ベリス | ベリス | Berisu | Berith | calls Belphegor ベルフェゴール様: Belphegor-sama | 我; you: 貴様ら. Lofty: no contractions | a demon disguised as the priest the party leads out of Millennium (ms0024). Object record N:object:p217b | speaker tags 司祭 and ベリス | 2026-11-23 |
| CH:astarte | character | アスタルテ | アスタルテ | Asutarute | Astarte | Baal: アスタルテ: Astarte | あたし, アタシ; you: あなた, アンタ. Rui's voice: sharp and casual, with contractions | what Rui is: the lustful part of Ishtar's soul, cast down as Astarte (ms0006). She holds the heroine's heart; joined with the heroine she becomes Ishtar, or she takes the body by force, or she stays herself at the hero's side (ms002b). Also the object records p219a and p21ac | speaker tag アスタルテ (ms002b) | 2026-11-23 |
| CH:ishtar | character | イシュタル | イシュタル | Ishutaru | Ishtar | Baal: 我が妻: my wife; 母なる神: Mother Goddess | 私, 吾; formal and gentle (ました, 参りましょう): no contractions. Calls Baal 我が君: my lord, and the hero by full name or bare given name | the goddess the heroine and Astarte become when the two are joined; wife of Baal (ms0006, ms002b). The cult is FA:ishtar | speaker tag イシュタル (ms002b) | 2026-11-23 |
| CH:baal | character | バール | バール | Bāru | Baal | Ishtar: 我が君: my lord | 我; you: 汝. Lofty and archaic: formal, no contractions, no thou. Calls the hero 我が息子: my son, and by full name | the god Baal as he speaks in the throne room of Bael's Castle: the speaker tag is バール though the narration says バエル (CH:bael); kept apart as in the Japanese. Beaten, he offers his flesh and blood, asks to be pierced with his sword (T:arashi), and becomes a toad (ms002b) | speaker tag バール (ms002b) | 2026-11-23 |
| CH:baalzephon | character | バールゼフォン | バールゼフォン | Bāruzefon | Baal Zephon | — | — | one of the minds inside Baal, with Adonis and Tammuz; he has one line: formal, no contractions (ms002c). Also the object record p219e; master (元締) of the Yoyogi Labor Camp: the soldiers and Yamase say バールゼフォン様: Baal Zephon-sama (ms005f); in the escape (ms006c) he condemns the party for bringing down the Tocho and for striking down バール様 (Baal-sama), and dies fighting them | speaker tag バールゼフォン (ms002c) | 2026-11-23 |
| CH:haagenti | character | ハアゲンティ | ハアゲンティ | Haagenti | Haagenti | the hero: 若者, おぬし: young man | それがし, お頼み申す: an old warrior's speech; formal, no contractions | keeper of a spring who covets the hero's Ame-no-Murakumo; first heard as 声 "Voice". The name is the demon table's (ms003a) | speaker tag ハアゲンティ (ms003a) | 2026-11-23 |
| CH:akimoto | character | 秋本 桃汰 | あきもと とうた | Akimoto Tōta | Akimoto Tota | — | — | provisional. A candidate called over the public address; only the name is heard (ms0055). Reading of 桃汰 unverified | script | 2026-11-23 |
| CH:tomita | character | 富田 安子 | とみた やすこ | Tomita Yasuko | Tomita Yasuko | — | — | provisional. A candidate called over the public address; only the name is heard (ms0055). Reading unverified | script | 2026-11-23 |
| CH:athirat | character | アシラト | アシラト | Ashirato | Athirat | — | a woman's speech (ものね, のね) | provisional, as the demon row N:object:p2040. One of the demon lords at the feast in the control computer room (ms0058); in the temple of Mother Venus (ms0067) she says わらわ (よのう, の): archaic and regal, no contractions; when she falls the heroine's abdomen comes away | speaker tag アシラト | 2026-11-23 |
| CH:leraje | character | レラジエ | レラジエ | Rerajie | Leraje | — | archaic and brief (左様: "Just so") | one of the demon lords at the feast in the control computer room (ms0058); in Ichigaya (ms0061) he is talkative and condescending (私; you: 君, 貴様 in the end; のだよ, かね): formal, no contractions. He ate the heroine's right arm at Hatsudai Shelter; before he gives his name his tag is 男性: Man (a figure in green) | speaker tag レラジエ | 2026-11-23 |
| CH:linda | character | リンダ | リンダ | Rinda | Linda | a Baal Soldier: リンダちゃん: Linda-chan | calls Barbara バーバラお姉様: Barbara-oneesama; soft and feminine (わ, よぉ) | a half-demon prostitute of the labor camp's pleasure quarter (ms005c) | speaker tag リンダ | 2026-11-23 |
| CH:eris | character | エリス | エリス | Erisu | Eris | a demon: エリスちゃん: Eris-chan | — | provisional: エリス could also be Elise or Ellis. A woman of the labor camp's pleasure quarter, named only, by a lovesick demon (ms005c) | script (named only) | 2026-11-23 |
| CH:charlotte | character | シャルロット | シャルロット | Sharurotto | Charlotte | a Baal Soldier: シャルロットちゃん: Charlotte-chan | — | a woman of the labor camp's pleasure quarter, named only, by a Baal Soldier who pines for her (ms005c) | script (named only) | 2026-11-23 |
| CH:doi | character | 土井 久美子 | どい くみこ | Doi Kumiko | Doi Kumiko | — | — | a woman of Pentagramma who does a party piece at the victory party, named only (ms005d) | script (named only) | 2026-11-23 |
| CH:takano | character | 高野 信彦 | たかの のぶひこ | Takano Nobuhiko | Takano Nobuhiko | — | — | a man of Pentagramma who does a party piece at the victory party, named only (ms005d) | script (named only) | 2026-11-23 |
| CH:adonis | character | アドニス | アドニス | Adonisu | Adonis | calls Bael バエル様: Bael-sama; the hero: family name + 君: -kun, bare family name when beaten. His household calls him アドニス様: Adonis-sama | 僕 and 私; you: 君, 貴様 when angry. Boyish and vain: smooth until he loses, then stammering bluster | recurring rival; serves Bael; his last fight is in Bael's Castle, once its barrier is gone (ms002b); absorbed by Baal, he speaks from inside Baal's mind in an ending (ms002c); the duel at the coliseum: he takes the spear and swears to fight fair; beaten, he is saved by Lamashtu (ms0062) | speaker tag アドニス | 2026-11-23 |
| CH:bael | character | バエル | バエル | Baeru | Bael | Adonis: バエル様: Bael-sama | 私; you: お前達, 貴様ら. Lofty and contemptuous: formal, no contractions, no thou (style guide) | lord of Bael's castle (バエルの城, バエルの牙城: "Bael's stronghold"). Not Baal (バール): kept apart as in the Japanese; in a room of the Yoyogi Labor Camp he waits for the initiated hero: "Death... means nothing to me", and calls him 我が忠実な下僕: "my faithful servant" (ms006d) | speaker tag バエル (dictionary entry B:0:8) | 2026-11-23 |
| CH:vepar | character | ヴェパル | ヴェパル | Veparu | Vepar | — | わらわ; you: そなた (the first guess here was 我 and 汝). An old-fashioned great lady (じゃ, ぞえ, かや): formal, uncontracted, no thou. Calls the hero をのこ: "lad"; laughs ホホホ: "Ho ho ho" | a water demon who rules her own castle; her 倦族 (for 眷族) are "my kindred". Every answer ends in the fight, and she shows a true form before she dies (ms0032) | speaker tag ヴェパル (ms0032) | 2026-11-23 |
| CH:hariti | character | ハリティー | ハリティー | Haritī | Hariti | — | 我; you: 汝. Archaic, as Vepar | Atlus spelling. Mother of Priyankara; 夜叉大菩薩鬼子母神 is "the great yaksha bodhisattva Kishimojin"; her gift is the Pomegranate Bell (ms0024); in the subspace under Kishimojin (ms0064) she says わらわ; you: そなた, 御主, and the hero family name + 殿: -dono (じゃ, たもれ, ぞえ): archaic and regal, no contractions. She gives the Pomegranate Bell and the Kala Vajra (from Mahakala) | speaker tag ハリティー | 2026-11-23 |
| CH:gabriel | character | ガブリエル | ガブリエル | Gaburieru | Gabriel | called ガブリエル様: Gabriel-sama. In a sentence 大天使ガブリエル is "the archangel Gabriel" (the race label 大天使 stays Herald) | no contractions; you: あなた. Polite in over half the lines: serene, complete sentences | Atlus spelling | speaker tag ガブリエル | 2026-11-23 |
| CH:baalsoldier | character | バール兵 | バールへい | Bāruhei | Baal Soldier | — | you: お前, 貴様. Rough barking speech: clipped imperatives. To a hero who has received the Initiation some speak with respect (行かれる, 戻られよ), others stay rough or turn friendly | also the object p2104. In Ginza they keep to their rooms, at peace with Mother Venus, and turn visitors out; one of them ignores even being tickled (ms0026); バエル兵 is "Bael's soldiers" (ms005b) | speaker tag バール兵 | 2026-11-23 |
| CH:akina | character | 明奈 | あきな | Akina | Akina | — | — | provisional. A resident's missing girlfriend, named once (ms0004 0:40). Reading unverified | script | 2026-11-23 |

## Speaker tags of unnamed people

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| SP:man | term | 男性 | だんせい | Dansei | Man | — | varies by scene | generic tag | script | 2026-11-23 |
| SP:woman | term | 女性 | じょせい | Josei | Woman | — | varies by scene | generic tag | script | 2026-11-23 |
| SP:youth | term | 若者 | わかもの | Wakamono | Young Man | — | — | generic tag; 青年 is also Young Man (ms0005 uses both for the same kind of person). 若者 does not show the speaker's sex: where the speech is a woman's, the tag is written Young Woman (ms0018 entries 22 and 31; parity manifest) | script | 2026-11-23 |
| SP:believer | term | 信者 | しんじゃ | Shinja | Believer | — | — | generic tag; 信者男 and 信者女 are "Male Believer" and "Female Believer" (ms0024) | script | 2026-11-23 |
| SP:miko | term | 巫女 | みこ | Miko | Priestess | — | — | generic tag; in town talk the 巫女 of Mother Venus are "priestesses" and its 神殿 "the temple" (ms0006, ms0018, ms0019, ms0026); the tag first appears in ms0061, for the two 巫女 of Mother Venus, and is written Priestess (it was listed as Shrine Maiden before any row used it); at the temple (ms0067) the priestesses' ぼうや and 素直な子 are "dear" and "the obliging ones"; ××× in the Japanese is kept masked as *** | script | 2026-11-23 |
| SP:noblelady | term | 高貴な女性 | こうきなじょせい | Kōkinajosei | Noble Lady | — | — | speaker tag of Shizuna before she gives her name (ms0067) | script | 2026-11-23 |
| SP:mikotachi | term | 巫女達 | みこたち | Mikotachi | Priestesses | — | — | speaker tag of the priestesses together (ms0067) | script | 2026-11-23 |
| SP:doctor | term | 医者 | いしゃ | Isha | Doctor | — | — | generic tag; 医師 is also Doctor; the doctor of the Resistance base is rough and casual (ms005a); the clinic doctors of ms0110 to ms0115; the doctor of ms0115 is stern and uncontracted, and charges Macca | script | 2026-11-23 |
| SP:girl | term | 少女 | しょうじょ | Shōjo | Girl | — | — | generic tag; 女の子 is Little Girl | script | 2026-11-23 |
| SP:boy | term | 男の子 | おとこのこ | Otokonoko | Boy | — | — | generic tag; 少年 is also Boy | script | 2026-11-23 |
| SP:nurse | term | 看護婦 | かんごふ | Kangofu | Nurse | — | varies by scene. Kusaka's nurses drawl (ですかぁ): one stretched word a line ("Take caaare!") | generic tag | script | 2026-11-23 |
| SP:scholar | term | 学者 | がくしゃ | Gakusha | Scholar | — | — | generic tag | script | 2026-11-23 |
| SP:dbmember | term | ＤＢ隊員 | ＤＢたいいん | ＤＢtaiin | DB Member | — | — | generic tag | script | 2026-11-23 |
| SP:dbmember-m | term | ＤＢ男性隊員 | ＤＢだんせいたいいん | ＤＢdanseitaiin | Male DB Member | — | commanding (たまえ) | generic tag | script | 2026-11-23 |
| SP:dbmember-f | term | ＤＢ女性隊員 | ＤＢじょせいたいいん | ＤＢjoseitaiin | Female DB Member | — | polite, firm | generic tag | script | 2026-11-23 |
| SP:bomber | term | 爆弾男 | ばくだんおとこ | Bakudan'otoko | Bomber | — | 俺様: rough and boastful, shaken after the fighting | a Resistance fighter who makes his own bombs | script | 2026-11-23 |
| SP:party | term | 一行 | いっこう | Ikkō | Party | — | — | tag for a line the whole party says together; in narration 一行 is "the party" | script | 2026-11-23 |
| SP:kanribu | faction | 管理部 | かんりぶ | Kanribu | Administration | — | calls Nishino 西野隊長: Captain Nishino | the shelter's administration, heard over the radio; it sets the Devil Buster entrance exam and makes the appointments. Its notices are stiff, with no contractions; 君 and 殿 after a full name are kept: -kun, -dono (ms0001, ms0017; ms0022: the exam result, where 貴殿 is "you") | script | 2026-11-23 |
| SP:reception | term | 受付 | うけつけ | Uketsuke | Receptionist | — | — | generic tag; the clinic receptionists of ms0110 to ms0112 (ms0112 formal and bureaucratic) | script | 2026-11-23 |
| SP:voice | term | 声 | こえ | Koe | Voice | — | often 我 / 汝: formal and uncontracted | generic tag | script | 2026-11-23 |
| SP:mystery | term | 謎な男 | なぞなおとこ | Nazonaotoko | Mysterious Man | — | — | generic tag; in the Tocho several (ms005d): the inventor who synthesizes liquor and a new bomb, the one in the treatment room, the one who frees the hero with Nekomusume | script | 2026-11-23 |
| SP:shadyman | term | 怪しい男 | あやしいおとこ | Ayashiiotoko | Shady Man | — | — | generic tag; 謎な男 is Mysterious Man (SP:mystery) | script | 2026-11-23 |
| SP:child | term | 子供 | こども | Kodomo | Child | — | — | generic tag | script | 2026-11-23 |
| SP:oldman | term | 老人 | ろうじん | Rōjin | Old Man | — | — | generic tag | script | 2026-11-23 |
| SP:womanwarrior | term | 女戦士 | おんなせんし | Onnasenshi | Woman Warrior | — | — | generic tag | script | 2026-11-23 |
| SP:obasan | term | おばさん | おばさん | Obasan | Middle-Aged Woman | — | — | generic tag; 19 cells with its colon and space, so her lines are broken short | script | 2026-11-23 |
| SP:prostitute | term | 娼婦 | しょうふ | Shōfu | Prostitute | — | — | generic tag (Bael's castle). In Dantalian's mouth 娼婦風情 is "that whore" | script | 2026-11-23 |
| SP:demon | term | 悪魔（タグ） | あくま | Akuma | Demon | — | — | generic tag: a nameless demon (ms000e: Adonis's messenger, rough, 俺 and お前; ms0010: Marduk before he gives his name). The seven untagged voices of the game-over screen are filed under it too (ms002a). The common noun is T:akuma | script | 2026-11-23 |
| SP:littlegirl | term | 女の子 | おんなのこ | Onnanoko | Little Girl | — | — | generic tag (Mei before she is named) | script | 2026-11-23 |
| SP:mansvoice | term | 男の声 | おとこのこえ | Otokonokoe | Man's Voice | — | — | generic tag: a man heard from another floor | script | 2026-11-23 |
| SP:beastvoice | term | 獣の声 | けもののこえ | Kemononokoe | Beast's Voice | — | — | generic tag: a howl heard from elsewhere, written "Awooooooooo" | script | 2026-11-23 |
| SP:deadsoul | term | 死人 | しにん | Shinin | Dead Soul | — | — | generic tag: the dead of the shelters wandering in Yomi, men and women alike | script | 2026-11-23 |
| SP:lostsoul | term | 亡者 | もうじゃ | Mōja | Lost Soul | — | — | generic tag: souls stuck together in Yomi, speaking in turn | script | 2026-11-23 |
| SP:kunitsukami | term | 国津神（タグ） | くにつかみ | Kunitsukami | Kunitsukami | — | — | generic tag: Hatsuseo-no-Mikoto before he names himself. The group is FA:kunitsu: "one of the Kunitsukami" | script | 2026-11-23 |
| SP:smallgirl | term | 小さな女の子 | ちいさなおんなのこ | Chiisanaonnanoko | Small Girl | — | — | generic tag: the smallest children; 女の子 is Little Girl | script | 2026-11-23 |
| SP:smallboy | term | 小さな男の子 | ちいさなおとこのこ | Chiisanaotokonoko | Small Boy | — | — | generic tag; 男の子 and 少年 are Boy | script | 2026-11-23 |
| SP:cardsoldier | term | トランプ兵士 | トランプへいし | Toranpuheishi | Card Soldier | — | — | a demi-human servant of Dr. Hirasawa: humble and formal. Narration: "the card soldier". The demon is N:object:p20fa. The tag トランプ兵隊 in Alice's palace is "Card Soldier" too (ms0032) | script | 2026-11-23 |
| SP:clockrabbit | term | 時計兎 | とけいうさぎ | Tokeiusagi | Clock Rabbit | — | — | a demi-human rabbit in a tailcoat: pedantic, hyper-polite, always in a hurry; あ～忙しい: "Ohh, busy". Narration: "the rabbit in the tailcoat" | script | 2026-11-23 |
| SP:investigator | term | 捜査官 | そうさかん | Sōsakan | Investigator | — | — | generic tag; Take Katsumi's 調査官 are the same people: investigators | script | 2026-11-23 |
| SP:clerk | term | 店員 | てんいん | Ten'in | Clerk | — | — | generic tag; the shop clerks of ms0100 to ms0106 each keep one voice: polite (ms0100), rude (ms0101), a pharmacy (ms0102), a friendly young man who calls the hero by family name and -kun (ms0103), a young woman who uses family name and -san (ms0104), a foreign-sounding hawker whose role language is carried by diction, not broken English (ms0105), a timid clerk (ms0106); ms010a sells software and summoning data | script | 2026-11-23 |
| SP:laborers | term | 労働者達 | ろうどうしゃたち | Rōdōshatachi | Laborers | — | — | generic tag; see T:laborer | script | 2026-11-23 |
| SP:laborer | term | 労働者（タグ） | ろうどうしゃ | Rōdōsha | Laborer | — | plain and blunt, with contractions | generic tag: a laborer of Hatsudai Shelter (ms001d). The plural tag is SP:laborers; the word in a sentence is T:laborer | script | 2026-11-23 |
| SP:oldwoman | term | 老女 | ろうじょ | Rōjo | Old Woman | — | — | generic tag; 老婆 is also Old Woman | script | 2026-11-23 |
| SP:dog | term | 犬 | いぬ | Inu | Dog | — | — | generic tag | script | 2026-11-23 |
| SP:halfdemon | term | 悪魔人 | あくまじん | Akumajin | Half-Demon | — | — | provisional with T:akumajin: the speaker tag of a half-demon. In Abaddon's cells: two rough men and a woman who has given up (ms0013); the women of the labor camp's pleasure quarter (ms005c) | script | 2026-11-23 |
| SP:angel | term | 天使 | てんし | Tenshi | Angel | — | — | generic tag; polite and solemn. The race label 天使 stays Divine; the angel speech type of demon conversation (ms6001) speaks the same way: God, the Lord, "my brethren" for 兄弟 | script | 2026-11-23 |
| SP:gentleman | term | 紳士 | しんし | Shinshi | Gentleman | — | 私: a rich, self-satisfied older man | generic tag | script | 2026-11-23 |
| SP:fakewoman | term | 偽女性 | にせじょせい | Nisejosei | Woman? | — | — | provisional. Literally "false woman": the tag replaces 女性 after the speaker says she used to be a man (ms0007 0:10); softened to a question mark | script | 2026-11-23 |
| SP:robot | term | ロボット | ロボット | Robotto | Robot | — | — | generic tag | script | 2026-11-23 |
| SP:combatrobot | term | 戦闘用ロボット | せんとうようロボット | Sentōyōrobotto | Combat Robot | — | — | generic tag | script | 2026-11-23 |
| SP:nursevoice | term | 看護婦の声 | かんごふのこえ | Kangofunokoe | Nurse's Voice | — | — | generic tag: a nurse heard from another room | script | 2026-11-23 |
| SP:mika | term | 美香ちゃん | みかちゃん | Mikachan | Mika-chan | — | a six-year-old; calls herself ミカ: Mika | speaker tag in the hero's childhood memory (ms0014) | script | 2026-11-23 |
| SP:mikamom | term | 美香ちゃんのお母さん | みかちゃんのおかあさん | Mikachannōkāsan | Mika-chan's Mom | — | shrill and formal (ですか, わ) | speaker tag (ms0014) | script | 2026-11-23 |
| SP:goddess | term | 女神（タグ） | めがみ | Megami | Goddess | — | 我, 私; you: そなた. Lofty: no contractions, no thou | speaker tag of the goddess who calls the hero "my beloved hunter" (ms0014; Ishtar, inferred from ms0006). Not the race Megami (N:race:2) | script | 2026-11-23 |
| SP:bloodiedhead | term | 血塗られた頭部 | ちぬられたとうぶ | Chinuraretatōbu | Bloodied Head | — | the heroine's voice: gentle, no contractions | speaker tag of the heroine's severed head in a vision (ms0014) | script | 2026-11-23 |
| SP:harajuku | term | 原宿シェルター（タグ） | はらじゅくシェルター | Harajukusherutā | Harajuku Shelter | — | terse radio reports | the shelter as a speaker tag over the radio (ms0014); the place is N:area:m0010 | script | 2026-11-23 |
| SP:monk | term | 僧 | そう | Sō | Monk | — | — | generic tag: Jukai before he gives his name (ms0015); 僧侶 in narration is "monk"; 僧侶 is also a speaker tag, written Monk: the monk of Kishimojin, Sonoda's old friend, who calls him 哲也: Tetsuya (ms0064); 住職 is "the head priest" | script | 2026-11-23 |
| SP:devilbuster | term | デビルバスター（タグ） | デビルバスター（タグ） | Debirubasutā（tagu） | Devil Buster | — | plain and helpful (かい, だな, くれ) | generic tag: the Devil Buster on duty at the Virtual Trainer (ms0016) | script | 2026-11-23 |
| SP:kyoiku | faction | 教育管理部 | きょういくかんりぶ | Kyōikukanribu | Education Office | — | official notices: stiff, no contractions; 殿 after the full name is kept as -dono | the shelter office that confirms degrees and takes the application for the Devil Buster entrance exam, read at the terminal in the hero's room; a short tag for the 66-cell radio window (ms0017) | script | 2026-11-23 |
| SP:worker | term | 作業員 | さぎょういん | Sagyōin | Worker | — | — | generic tag: the people rebuilding the shelter; 作業者 is "the workers" (ms0018) | script | 2026-11-23 |
| SP:shopkeeper | term | 店主 | てんしゅ | Tenshu | Shopkeeper | — | — | generic tag; 店員 is Clerk (ms0019) | script | 2026-11-23 |
| SP:all | term | 全員 | ぜんいん | Zen'in | All | — | — | tag for a line the whole squad says together (ms001a) | script | 2026-11-23 |
| SP:everyone | term | 一同 | いちどう | Ichidō | Everyone | — | — | tag for a line the whole party says together; 一行 is Party (ms001a) | script | 2026-11-23 |
| SP:operator | term | オペレーター | オペレーター | Operētā | Operator | — | — | Administration's radio operator: official, no contractions (ms001a) | script | 2026-11-23 |
| SP:guardrobot | term | ガードロボット | ガードロボット | Gādorobotto | Guard Robot | — | a katakana machine voice: plain, terse sentences with no contractions; broken, it runs its phrases together | the robot that guards the way to the bulkhead on 1F of Hatsudai Shelter; "the guard robot" in narration (ms001b) | script | 2026-11-23 |
| SP:scientist | term | 科学者 | かがくしゃ | Kagakusha | Scientist | — | わし; an old man's speech (じゃ, のぅ): no contractions; laughs フォッフォッフォ: "Ho ho ho!" | generic tag. The speech at left is the old scientist of the Farm's tree area (ms001b); the scientist on the dining-hall floor (ms001d) is another man (君, たまえ): mild and bookish, light contractions | script | 2026-11-23 |
| SP:cook | term | 調理師 | ちょうりし | Chōrishi | Cook | — | — | generic tag (ms001c) | script | 2026-11-23 |
| SP:waitress | term | ウエイトレス | ウエイトレス | Ueitoresu | Waitress | — | stretches her words (ませー, さーい) | generic tag: the waitresses of Hatsudai Shelter's dining rooms (ms001c, ms001d). お客様 to the hero is "sir" | script | 2026-11-23 |
| SP:priest | term | 司祭 | しさい | Shisai | Priest | — | polite and devout: no contractions | generic tag: the priests of Millennium (ms0024) | script | 2026-11-23 |
| SP:guardian | term | ガーディアン（タグ） | ガーディアン（タグ） | Gādian（tagu） | Guardian | — | rough with intruders (俺, 貴様): contractions; polite to visitors: none | generic tag: Millennium's security troops (T:guardian); once misspelled ガーティアン (ms0024) | script | 2026-11-23 |
| SP:evoice | term | 電子音声 | でんしおんせい | Denshionsei | Electronic Voice | — | polite machine prompts | the password door of Millennium (ms0024); the aura reading at the gate of the Resistance base, written in katakana: plain sentence case, as the machine voice of ms0016 (ms005a) | script | 2026-11-23 |
| SP:ishtarbeliever | term | イシュタル信者 | イシュタルしんじゃ | Ishutarushinja | Ishtar Believer | — | polite, no contractions; says Ishtar-sama | a townsperson of Ginza who sends travelers to the temple of Mother Venus (ms0026) | script | 2026-11-23 |
| SP:usagi | term | ウサギ | ウサギ | Usagi | Rabbit | — | — | the doorkeeper of Alice's palace: polite; attacks once Alice has been made to cry. Narration: "the Rabbit" (ms0032) | script | 2026-11-23 |
| SP:izuminoseirei | term | 泉の精霊 | いずみのせいれい | Izuminoseirei | Spirit of the Spring | — | お前, おらん, であろうが: lofty and old-fashioned, no contractions | speaker tag of the spirit that rises when a weapon is thrown into a spring, after the fable of the golden axe; "the spirit of the spring" in narration (ms003a) | script | 2026-11-23 |
| SP:izumigirla | term | 泉のお姉さんα | いずみのおねえさんアルファ | Izuminōnēsan'arufa | Spring Girl Alpha | — | brisk and casual; the senior of the two | speaker tag: one of two attendants soaking in a spring who recite its benefits in turn; thoughts in brackets (ms003a) | script | 2026-11-23 |
| SP:izumigirlb | term | 泉のお姉さんβ | いずみのおねえさんベータ | Izuminōnēsanbēta | Spring Girl Beta | Alpha: 先輩: Senpai | polite and timid (ます forms) | speaker tag: the junior attendant (ms003a) | script | 2026-11-23 |
| SP:izumigirls | term | 泉のお姉さん達 | いずみのおねえさんたち | Izuminōnēsantachi | Spring Girls | — | — | speaker tag: both attendants together (ms003a) | script | 2026-11-23 |
| SP:bartender | term | バーテン | バーテン | Bāten | Bartender | — | polite and short of words; no contractions | speaker tag in the bars (ms0040) | script | 2026-11-23 |
| SP:newally | term | （合体で生まれた仲魔） | — | — | (new ally) | — | — | not a tag: the speaker id of the demon born of a fusion. Its greeting has a plain form and 19 ways of speaking; the race and the name are printed by the program, race first (ms003e entries 5 and 26) | script | 2026-11-23 |
| SP:debugmsg | term | デバッグＭＳＧ | デバッグＭＳＧ | DebagguＭＳＧ | Debug MSG | — | — | tag of a message left for testing in the software shop script (ms0042) | script | 2026-11-23 |
| SP:patient | term | 患者 | かんじゃ | Kanja | Patient | — | — | generic tag on the medical floor of Hatsudai Shelter: a man, a woman or a child, each with a voice of their own (ms0051) | script | 2026-11-23 |
| SP:mother | term | 母親 | ははおや | Hahaoya | Mother | — | — | generic tag: a mother sheltering with her family (ms0051). The hero's own mother is CH:mom | script | 2026-11-23 |
| SP:father | term | 父親 | ちちおや | Chichioya | Father | — | — | generic tag: a father sheltering with his family (ms0051). The hero's own father is CH:dad | script | 2026-11-23 |
| SP:emihayasaka | term | 英美と早坂 | えみとはやさか | Emitohayasaka | Emi and Hayasaka | — | — | tag of a line the two say together, answering Nishino's orders (ms0052) | script | 2026-11-23 |
| SP:examiner | term | ＤＢ試験官 | ＤＢしけんかん | ＤＢshikenkan | DB Examiner | — | commanding (たまえ) | generic tag: the Devil Buster who oversees the candidates in the meeting room (ms0055) | script | 2026-11-23 |
| SP:candidate-m | term | 受験者男 | じゅけんしゃおとこ | Jukenshaotoko | Male Candidate | — | 僕; nervous | generic tag: a candidate waiting for the exam result (ms0055) | script | 2026-11-23 |
| SP:candidate-f | term | 受験者女 | じゅけんしゃおんな | Jukenshaonna | Female Candidate | — | 私; breezy | generic tag: a candidate waiting for the exam result (ms0055) | script | 2026-11-23 |
| SP:announce | term | アナウンスの声 | アナウンスのこえ | Anaunsunokoe | Announcement | — | formal orders (～する事) | generic tag: the public address voice that calls the candidates by number and name + 君: "Candidate No. 1225, Akimoto Tota-kun." (ms0055); the tag アナウンス alone is Announcement too: the call to the squad room in the Resistance base (ms005b) | script | 2026-11-23 |
| SP:oyaji | term | オヤジ | オヤジ | Oyaji | Old Man | — | gruff and plain, with contractions; you: お前, お前さん | generic tag: the keeper of the armory in Hatsudai Shelter. The hero calls him おっちゃん: "the old man", and "Old man" to his face (ms0057); the keeper of the armory in the Resistance base has the same tag, and 男性: Man in other rows of the same scene (ms005a); in ms005c the old man who delivers food to the labor camp (食料搬入業者のオヤジ); written おやじ in the bars: Old Man too (ms00b1, ms00b5, ms00b8) | script | 2026-11-23 |
| SP:hostage | term | 人質 | ひとじち | Hitojichi | Hostage | — | — | generic tag: the armory's keeper, held in the staged hostage-taking that ends the entrance exam (ms0057) | script | 2026-11-23 |
| SP:workman | term | 作業員のおっちゃん | — | — | Workman | — | gruff and casual, with contractions (ya, holler); you: お前 | generic tag: a workman who hears a noise in the armory and sends the hero in alone (ms0059). 作業員 alone is Worker | script | 2026-11-23 |
| SP:tsuwamono | term | 強者 | つわもの | Tsuwamono | Veteran | — | rough and mocking; you: お前 | generic tag: a seasoned fighter of the Resistance base, who calls the hero ヒヨっ子: "greenhorn" (ms005a) | script | 2026-11-23 |
| SP:resistance | term | レジスタンス（タグ） | レジスタンス（タグ） | Rejisutansu（tagu） | Resistance | — | curt orders | generic tag: a member of the Resistance at the forward base (ms005a) | script | 2026-11-23 |
| SP:bakuha | term | 爆破部隊（タグ） | — | — | Demolition Unit | — | — | generic tag: the unit answers Watanabe as one at the briefing (ms005b) | script | 2026-11-23 |
| SP:kaiho | term | 解放部隊（タグ） | — | — | Liberation Unit | — | — | generic tag: the unit answers Watanabe as one at the briefing (ms005b) | script | 2026-11-23 |
| SP:demonwoman | term | 女悪魔 | おんなあくま | Onnākuma | demon woman | — | — | not a speaker tag: the women of the Grand Pleasure Quarter as a group (CH:wendy to CH:sherry, CH:josephine), who take MAG from their customers. うふふ is "Hee hee"; in ms0062 女悪魔 is also a speaker tag, written Demon Woman: the hostesses of the Shinjuku Ground Zero coliseum (bubbly, drawn-out vowels; ボウヤ: "little boy") | script | 2026-11-23 |
| SP:synthvoice | term | 人工音声 | じんこうおんせい | Jinkōonsei | Synthetic Voice | — | polite machine prompts (して下さい) | generic tag: the voice of the shelter network terminal, Shelter-Server ADAM-23, reached by radio: "Please select a number......" (ms006a). Not the Electronic Voice of doors and gates (SP:evoice) | script | 2026-11-23 |
| SP:youngman | term | 若い男 | わかいおとこ | Wakaiotoko | Young Man | — | — | generic tag; 若者 is Young Man too (SP:youth) (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:youngwoman | term | 若い女性 | わかいじょせい | Wakaijosei | Young Woman | — | polite (ですわ) | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:mutantwoman | term | 女ミュータント | おんなミュータント | Onnamyūtanto | Mutant Woman | — | cool, knowing; laughs ふふふ: "hee hee hee" | generic tag: a mutant of Kanda who ran from the hidden town in Ariake (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:cyberman | term | サイバーな男 | サイバーなおとこ | Saibānaotoko | Cyberized Man | — | rough, slangy (ダチ: buddy) | generic tag: a man with cyber parts (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:cyberwoman | term | サイバーな女 | サイバーなおんな | Saibānaonna | Cyberized Woman | — | casual, chatty | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:younglass | term | 若い娘 | わかいむすめ | Wakaimusume | Young Lass | — | sharp, casual (アタシ) | generic tag: a half-demon woman in a bar (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:crazedman | term | イカレタ男 | イカレタおとこ | Ikaretaotoko | Crazed Man | — | broken phrases; ケケケケ is "keh keh keh keh" | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:suspiciousman | term | 怪しげな男 | あやしげなおとこ | Ayashigenaotoko | Suspicious Man | — | rough, mocking | generic tag; 怪しい男 is Shady Man (SP:shadyman) (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:scantywoman | term | 肌も露な女性 | はだもあらわなじょせい | Hadamoarawanajosei | Scantily Clad Woman | — | flirtatious (うふふ) | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:halfdemonman | term | 悪魔人男性 | あくまじんだんせい | Akumajindansei | Half-Demon Man | — | rough (ねーよ) | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:olderwoman | term | 艶っぽい熟女 | つやっぽいじゅくじょ | Tsuyappoijukujo | Alluring Older Woman | — | sultry | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:shabbyman | term | みすぼらしい男 | みすぼらしいおとこ | Misuborashiiotoko | Shabby Man | — | — | generic tag: a refugee at Ebisu (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:catprostitute | term | 猫悪魔人娼婦 | ねこあくまじんしょうふ | Nekoakumajinshōfu | Cat Half-Demon Prostitute | — | flirtatious; calls the hero ボウヤ ("cutie") | generic tag (Roppongi) (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:dirtyoldman | term | ひひじじい | ひひじじい | Hihijijii | Dirty Old Man | — | old man's voice (ぢゃ) | generic tag (狒々爺) (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:pretentiousman | term | キザな男 | キザなおとこ | Kizanaotoko | Pretentious Man | — | affected, archaic (ぬ) | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:birdprostitute | term | 鳥悪魔人娼婦 | とりあくまじんしょうふ | Toriakumajinshōfu | Bird Half-Demon Prostitute | — | — | generic tag (Roppongi) (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:hdprostitute | term | 悪魔人娼婦 | あくまじんしょうふ | Akumajinshōfu | Half-Demon Prostitute | — | — | generic tag (Roppongi) (bars, ms00b0 to ms00b8) | script | 2026-11-23 |
| SP:laborertype | term | 労働者風の男 | ろうどうしゃふうのおとこ | Rōdōshafūnōtoko | Laborer-Type Man | — | — | generic tag (bars, ms00b0 to ms00b8) | script | 2026-11-23 |

## Factions and ranks

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| FA:db | faction | デビルバスター | デビルバスター | Debirubasutā | Devil Buster | — | — | the shelter force; short form DB (ＤＢ). 第一部隊 is "Unit 1", 第二部隊 "Unit 2" | script | 2026-11-23 |
| FA:leader | term | リーダー | リーダー | Rīdā | the Leader | — | — | Pentagramma's leader (渡邊), used as a title: capital L, with "the" | script | 2026-11-23 |
| FA:ouen | term | 応援部隊 | おうえんぶたい | Ōenbutai | reinforcements | — | — | the party's role in the assault on Bael's castle. 精鋭部隊: "elite unit"; 討伐隊: "strike team"; 先発部隊: "advance unit"; 第二次攻撃部隊: "second assault unit" | script | 2026-11-23 |
| FA:pentagramma | faction | ペンタグランマ | ペンタグランマ | Pentaguranma | Pentagramma | — | — | the resistance militia; レジスタンス is "the Resistance" | public sources | 2026-11-23 |
| FA:baalcult | faction | バール教団 | バールきょうだん | Bārukyōdan | the Baal Cult | — | — | バール教徒 is "Baal cultists". バール is Baal, バエル is Bael (the castle, the Baelite race): kept apart as in the Japanese | areas m0020, m0031 | 2026-11-23 |
| FA:ishtar | faction | イシュタル教団 | イシュタルきょうだん | Ishutarukyōdan | the Ishtar Cult | — | — | Mother Venus and the Hammer of Ishtar together | public sources | 2026-11-23 |
| FA:millennium | faction | ミレニアム | ミレニアム | Mireniamu | Millennium | — | — | a sect; its figurehead is Maitreya (救世主マイトレーヤ: the savior Maitreya; 偽救世主: false savior). 上位者, the chosen rank of its believers, is "a Superior" (T:joisha) | areas m0011, m0053 | 2026-11-23 |
| FA:elseilam | faction | エルセイラム | エルセイラム | Eruseiramu | Elseilam | — | — | provisional. The group that keeps Shibuya's barrier; romanised | public sources | 2026-11-23 |
| FA:messian | faction | メシア教会 | メシアきょうかい | Meshiakyōkai | the Messian Church | — | — | Atlus (Messian). The believers of Shibuya; their keepers of the barrier are Elseilam (FA:elseilam) | script | 2026-11-23 |
| FA:kunitsu | faction | 国津神 | くにつかみ | Kunitsukami | the Kunitsukami | — | — | earthly gods | public sources | 2026-11-23 |
| FA:amatsu | faction | 天津神 | あまつかみ | Amatsukami | the Amatsukami | — | — | heavenly gods | public sources | 2026-11-23 |
| FA:taicho | term | 隊長 | たいちょう | Taichō | Captain | address: "Captain"; after a name: "Captain Nishino" | — | ranks and professions are translated; suffix honorifics are kept (style guide) | script | 2026-11-23 |
| FA:hakase | term | 博士 | はかせ | Hakase | Dr.; Doctor | "Dr. Hirasawa"; alone as address: "Doctor" | — | translated as a profession | script | 2026-11-23 |

## Stats and battle values

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| ST:intuition | term | 直感 | ちょっかん | Chokkan | Intuition | — | — | short form ITN | src/Game/statuspanel.c | 2026-11-23 |
| ST:willpower | term | 精神力 | せいしんりょく | Seishinryoku | Willpower | — | — | short form WIL | src/Game/statuspanel.c | 2026-11-23 |
| ST:magic | term | 魔力 | まりょく | Maryoku | Magic | — | — | Atlus. Short form MAG is taken by Magnetite: use MGC | src/Game/statuspanel.c | 2026-11-23 |
| ST:intelligence | term | 知力 | ちりょく | Chiryoku | Intelligence | — | — | Atlus. Short form INT | src/Game/statuspanel.c | 2026-11-23 |
| ST:grace | term | 加護 | かご | Kago | Grace | — | — | provisional. Divine protection. Short form GRC | src/Game/statuspanel.c | 2026-11-23 |
| ST:strength | term | 強さ | つよさ | Tsuyosa | Strength | — | — | Atlus. Short form STR | src/Game/statuspanel.c | 2026-11-23 |
| ST:vitality | term | 体力 | たいりょく | Tairyoku | Vitality | — | — | Atlus. Short form VIT | src/Game/statuspanel.c | 2026-11-23 |
| ST:agility | term | 敏捷性 | びんしょうせい | Binshōsei | Agility | — | — | Atlus. Short form AGI | src/Game/statuspanel.c | 2026-11-23 |
| ST:dexterity | term | 器用さ | きようさ | Kiyōsa | Dexterity | — | — | Atlus (SMT IV). Short form DEX | src/Game/statuspanel.c | 2026-11-23 |
| ST:charisma | term | 魅力 | みりょく | Miryoku | Charisma | — | — | "Charm" is kept for the condition 魅了. Short form CHA | src/Game/statuspanel.c | 2026-11-23 |
| ST:luck | term | 命運 | めいうん | Meiun | Luck | — | — | Atlus has Luck for 運. Short form LUK | src/Game/statuspanel.c | 2026-11-23 |
| ST:skill | term | 技能 | ぎのう | Ginō | Skill | — | — | the four skill values: Sword, Shooting, Sorcery, Computer | src/Game/statuspanel.c | 2026-11-23 |
| ST:hit | term | 命中 | めいちゅう | Meichū | Hit | — | — | also drawn into bitmap 0503 | src/Game/statuspanel.c | 2026-11-23 |
| ST:attack | term | 攻撃 | こうげき | Kōgeki | Attack | — | — | also drawn into bitmap 0503 | src/Game/statuspanel.c | 2026-11-23 |
| ST:evade | term | 回避 | かいひ | Kaihi | Evade | — | — | also drawn into bitmap 0503 | src/Game/statuspanel.c | 2026-11-23 |
| ST:defense | term | 防御 | ぼうぎょ | Bōgyo | Defense | — | — | also drawn into bitmap 0503. American spelling throughout (the game's own button reads DEFENSE) | src/Game/statuspanel.c | 2026-11-23 |
| ST:ammo | term | 弾数 | だんすう | Dansū | Ammo | — | — |  | src/Game/statuspanel.c | 2026-11-23 |
| ST:blood | term | 血液型 Ａ／Ｂ／ＡＢ／Ｏ | けつえきがた | Ketsuekigata | blood type A / B / AB / O | — | — |  | src/Script/scriptactor.c | 2026-11-23 |
| ST:att-plead | term | 哀願的 | あいがんてき | Aiganteki | Pleading | — | — | demon attitude shown by analysis | src/Game/treasurebox.c | 2026-11-23 |
| ST:att-friendly | term | 友好的 | ゆうこうてき | Yūkōteki | Friendly | — | — |  | src/Game/treasurebox.c | 2026-11-23 |
| ST:att-vhostile | term | 超敵対的 | ちょうてきたいてき | Chōtekitaiteki | Very Hostile | — | — |  | src/Game/treasurebox.c | 2026-11-23 |
| ST:att-hostile | term | 敵対的 | てきたいてき | Tekitaiteki | Hostile | — | — |  | src/Game/treasurebox.c | 2026-11-23 |
| ST:att-normal | term | 通常 | つうじょう | Tsūjō | Normal | — | — |  | src/Game/treasurebox.c | 2026-11-23 |

## Conditions

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| CD:ash | term | 灰 | はい | Hai | Ash | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:dead | term | 死 | し | Shi | Dead | — | — | Atlus pairs Dead and Dying | src/Game/character.c | 2026-11-23 |
| CD:dying | term | 瀕死 | ひんし | Hinshi | Dying | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:collapse | term | 昏倒 | こんとう | Kontō | Out Cold | — | — | short form KO (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:stone | term | 石化 | せきか | Sekika | Stone | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:paralyze | term | 麻痺 | まひ | Mahi | Paralyze | — | — | Atlus; short form Paral. (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:frozen | term | 凍結 | とうけつ | Tōketsu | Frozen | — | — | the heavier of the two ice states | src/Game/character.c | 2026-11-23 |
| CD:possessed | term | 憑依 | ひょうい | Hyōi | Possessed | — | — | short form Poss. (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:zombie | term | ゾンビ | ゾンビ | Zonbi | Zombie | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:curse | term | 呪い | のろい | Noroi | Curse | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:stun | term | 気絶 | きぜつ | Kizetsu | Stun | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:suffocate | term | 窒息 | ちっそく | Chissoku | Suffocate | — | — | short form Suffo. (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:bind | term | 禁縛 | きんばく | Kinbaku | Bind | — | — | Atlus. 金縛り in descriptions is the same state | src/Game/character.c | 2026-11-23 |
| CD:sleep | term | 眠り | ねむり | Nemuri | Sleep | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:fear | term | 恐慌 | きょうこう | Kyōkō | Fear | — | — | caused by roars and threats. "Panic" is kept for 混乱, as Atlus has it | src/Game/character.c | 2026-11-23 |
| CD:venom | term | 猛毒 | もうどく | Mōdoku | Venom | — | — | the heavier poison | src/Game/character.c | 2026-11-23 |
| CD:poison | term | 毒 | どく | Doku | Poison | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:halluc | term | 幻覚 | げんかく | Genkaku | Hallucination | — | — | short form Hallu. (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:charm | term | 魅了 | みりょう | Miryō | Charm | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:panic | term | 混乱 | こんらん | Konran | Panic | — | — | Atlus (Pulinpa and Panic Voice cause it) | src/Game/character.c | 2026-11-23 |
| CD:dance | term | 舞踏 | ぶとう | Butō | Dance | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:shock | term | 感電 | かんでん | Kanden | Shock | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:chill | term | 氷結 | ひょうけつ | Hyōketsu | Chill | — | — | the lighter of the two ice states | src/Game/character.c | 2026-11-23 |
| CD:burn | term | 炎上 | えんじょう | Enjō | Burn | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:blind | term | 盲目 | もうもく | Mōmoku | Blind | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:mute | term | 封魔 | ふうま | Fūma | Mute | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:doze | term | 居眠り | いねむり | Inemuri | Doze | — | — | the lighter of the two sleep states | src/Game/character.c | 2026-11-23 |
| CD:berserk | term | 狂戦士 | きょうせんし | Kyōsenshi | Berserk | — | — | short form Bersk. (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:high | term | ハイ | ハイ | Hai | High | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:drunk | term | 泥酔 | でいすい | Deisui | Drunk | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:tipsy | term | ほろ酔 | ほろよい | Horoyoi | Tipsy | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:happy | term | 幸福 | こうふく | Kōfuku | Happy | — | — | Atlus | src/Game/character.c | 2026-11-23 |
| CD:slime | term | ｽﾗｲﾑ | ｽﾗｲﾑ | ｽﾗｲﾑ | Slime | — | — |  | src/Game/character.c | 2026-11-23 |
| CD:vampire | term | 吸血 | きゅうけつ | Kyūketsu | Vampire | — | — | short form Vamp. (6-cell status column) | src/Game/character.c | 2026-11-23 |
| CD:wound | term | 外傷 | がいしょう | Gaishō | Wound | — | — |  | src/Game/character.c | 2026-11-23 |

## Demon races (種族)

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:race:0 | race | 種族不明 | しゅぞくふめい | Shuzokufumei | Unknown | — | — | placeholder row of the table | et0000 race table | 2026-11-23 |
| N:race:1 | race | 魔神 | まじん | Majin | Deity | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:2 | race | 女神 | めがみ | Megami | Megami | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:3 | race | 破壊神 | はかいしん | Hakaishin | Fury | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:4 | race | 鬼神 | きしん | Kishin | Kishin | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:5 | race | 大天使 | だいてんし | Daitenshi | Herald | — | — | Atlus since Strange Journey; "Seraph" in Nocturne and the SMT I list. Herald chosen as the current form | et0000 race table | 2026-11-23 |
| N:race:6 | race | 地母神 | ちぼしん | Chiboshin | Lady | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:7 | race | 龍神 | りゅうじん | Ryūjin | Dragon | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:8 | race | 霊鳥 | れいちょう | Reichō | Avian | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:9 | race | 神獣 | しんじゅう | Shinjū | Avatar | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:10 | race | 聖獣 | せいじゅう | Seijū | Holy | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:11 | race | 精霊 | せいれい | Seirei | Element | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:12 | race | 天使 | てんし | Tenshi | Divine | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:13 | race | 降天使 | こうてんし | Kōtenshi | Descended | — | — | provisional. No Atlus English: a race of this game (Goetic spirits who came down, set against 堕天使 Fallen). Reading unverified | et0000 race table | 2026-11-23 |
| N:race:14 | race | 龍王 | りゅうおう | Ryūō | Snake | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:15 | race | 妖鳥 | ようちょう | Yōchō | Flight | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:16 | race | 魔獣 | まじゅう | Majū | Beast | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:17 | race | 妖魔 | ようま | Yōma | Yoma | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:18 | race | 夜魔 | やま | Yama | Night | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:19 | race | 水妖 | すいよう | Suiyō | Suiyo | — | — | provisional. No Atlus English. Romanised as Atlus does for Yoma, Jirae, Jaki and Touki. "Nymph" is avoided: Atlus uses it for 天女, and ニンフ is a demon here | et0000 race table | 2026-11-23 |
| N:race:20 | race | 妖精 | ようせい | Yōsei | Fairy | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:21 | race | 樹精 | じゅせい | Jusei | Tree | — | — | provisional. No Atlus English for 樹精; Atlus "Tree" is 神樹, the benign plant race, which has the same role | et0000 race table | 2026-11-23 |
| N:race:22 | race | 鬼女 | きじょ | Kijo | Femme | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:23 | race | 闘鬼 | とうき | Tōki | Touki | — | — | Atlus (SMT I list, Devil Survivor) | et0000 race table | 2026-11-23 |
| N:race:24 | race | 妖鬼 | ようき | Yōki | Brute | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:25 | race | 地霊 | じれい | Jirei | Jirae | — | — | Atlus. A fan compendium reads 地霊 as ちれい; the Atlus form is kept | et0000 race table | 2026-11-23 |
| N:race:26 | race | 魔人 | まじん | Majin | Fiend | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:27 | race | デモノイド | デモノイド | Demonoido | Demonoid | — | — | romanised; the SMT II race was never localised | et0000 race table | 2026-11-23 |
| N:race:28 | race | 獣人 | じゅうじん | Jūjin | Therian | — | — | Atlus (SMT I list) | et0000 race table | 2026-11-23 |
| N:race:29 | race | イシュタル信者 | イシュタルしんじゃ | Ishutarushinja | Ishtarite | — | — | provisional. Follower of Ishtar; formed like Atlus Messian and Gaean | et0000 race table | 2026-11-23 |
| N:race:30 | race | バエル信者 | バエルしんじゃ | Baerushinja | Baelite | — | — | provisional. Follower of Bael; the table writes バエル here though the cult is バール教団 (Baal Cult) | et0000 race table | 2026-11-23 |
| N:race:31 | race | 狂人 | きょうじん | Kyōjin | Maniac | — | — | provisional. No Atlus English. Human madmen: bikers, punks, junkies | et0000 race table | 2026-11-23 |
| N:race:32 | race | 兵士 | へいし | Heishi | Soldier | — | — |  | et0000 race table | 2026-11-23 |
| N:race:33 | race | 人 | ひと | Hito | Human | — | — |  | et0000 race table | 2026-11-23 |
| N:race:34 | race | 犬 | いぬ | Inu | Dog | — | — |  | et0000 race table | 2026-11-23 |
| N:race:35 | race | 外道 | げどう | Gedō | Foul | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:36 | race | 傀儡 | くぐつ | Kugutsu | Puppet | — | — | provisional. 傀儡: animated objects. Atlus romanises the demon クグツ as Kugutsu; the race is translated instead of using a Japanese word few players know | et0000 race table | 2026-11-23 |
| N:race:37 | race | マシン | マシン | Mashin | Machine | — | — | Atlus (SMT I list) | et0000 race table | 2026-11-23 |
| N:race:38 | race | 悪霊 | あくりょう | Akuryō | Spirit | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:39 | race | 屍鬼 | しき | Shiki | Undead | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:40 | race | 幽鬼 | ゆうき | Yūki | Haunt | — | — | Atlus (Ghost in SMT IV only) | et0000 race table | 2026-11-23 |
| N:race:41 | race | 邪鬼 | じゃき | Jaki | Jaki | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:42 | race | 妖樹 | ようじゅ | Yōju | Wood | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:43 | race | 妖獣 | ようじゅう | Yōjū | Wilder | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:44 | race | 凶鳥 | きょうちょう | Kyōchō | Raptor | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:45 | race | 邪龍 | じゃりゅう | Jaryū | Drake | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:46 | race | 下魔 | げま | Gema | Minion | — | — | provisional. 下魔: lesser demons and familiars. No Atlus English; reading unverified | et0000 race table | 2026-11-23 |
| N:race:47 | race | 堕天使 | だてんし | Datenshi | Fallen | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:48 | race | 悪魔 | あくま | Akuma | Devil | — | — | Atlus (SMT V race 悪魔). In running text 悪魔 is "demon" | et0000 race table | 2026-11-23 |
| N:race:49 | race | 邪神 | じゃしん | Jashin | Vile | — | — | Atlus | et0000 race table | 2026-11-23 |
| N:race:50 | race | 魔王 | まおう | Maō | Tyrant | — | — | Atlus | et0000 race table | 2026-11-23 |

## Race groups (大種族)

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:demon-class:0 | race | 大種族不明 | だいしゅぞくふめい | Daishuzokufumei | Unknown | — | — | placeholder row | et0000 class table | 2026-11-23 |
| N:demon-class:1 | race | 天神系 | てんじんけい | Tenjinkei | Celestial | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:2 | race | 鬼神系 | きしんけい | Kishinkei | War God | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:3 | race | 魔族系 | まぞくけい | Mazokukei | Demonkind | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:4 | race | 飛天系 | ひてんけい | Hitenkei | Angelic | — | — | provisional. 飛天: heavenly flying beings; holds the angel races | et0000 class table | 2026-11-23 |
| N:demon-class:5 | race | 龍族系 | りゅうぞくけい | Ryūzokukei | Dragonkind | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:6 | race | 鳥族系 | ちょうぞくけい | Chōzokukei | Birdkind | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:7 | race | 獣族系 | じゅうぞくけい | Jūzokukei | Beastkind | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:8 | race | 鬼族系 | きぞくけい | Kizokukei | Onikind | — | — | provisional. 鬼: "oni" kept as a Japanese word English readers know | et0000 class table | 2026-11-23 |
| N:demon-class:9 | race | 精霊系 | せいれいけい | Seireikei | Elemental | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:10 | race | 邪霊系 | じゃれいけい | Jareikei | Evil Spirit | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:11 | race | 外道系 | げどうけい | Gedōkei | Foulkind | — | — | provisional. Follows the race Foul | et0000 class table | 2026-11-23 |
| N:demon-class:12 | race | 人系 | ひとけい | Hitokei | Humankind | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:13 | race | 魔人系 | まじんけい | Majinkei | Fiendkind | — | — | provisional. Follows the race Fiend | et0000 class table | 2026-11-23 |
| N:demon-class:14 | race | 無生物 | むせいぶつ | Museibutsu | Inanimate | — | — | provisional | et0000 class table | 2026-11-23 |
| N:demon-class:15 | race | 草木系 | そうもくけい | Sōmokukei | Plantkind | — | — | provisional | et0000 class table | 2026-11-23 |

## Pantheons (神族)

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:pantheon:0 | term | 神族不明 | しんぞくふめい | Shinzokufumei | Unknown | — | — | placeholder row | et0000 pantheon table | 2026-11-23 |
| N:pantheon:1 | term | 天津神族 | あまつかみぞく | Amatsukamizoku | Amatsukami | — | — | heavenly gods of Japan. The Atlus race label is "Amatsu"; the full word is used for the pantheon | et0000 pantheon table | 2026-11-23 |
| N:pantheon:2 | term | 国津神族 | くにつかみぞく | Kunitsukamizoku | Kunitsukami | — | — | earthly gods of Japan. Atlus race label "Kunitsu" | et0000 pantheon table | 2026-11-23 |
| N:pantheon:3 | term | ヘブライ神族 | ヘブライしんぞく | Heburaishinzoku | Hebrew | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:4 | term | 仙族 | せんぞく | Senzoku | Xian | — | — | provisional. Taoist immortals (仙); pinyin, as Atlus does for Chinese figures | et0000 pantheon table | 2026-11-23 |
| N:pantheon:5 | term | ディーヴァ神族 | ディーヴァしんぞく | Dīvashinzoku | Deva | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:6 | term | 阿修羅神族 | あしゅらしんぞく | Ashurashinzoku | Asura | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:7 | term | 夜叉神族 | やしゃしんぞく | Yashashinzoku | Yaksha | — | — | Atlus spelling of ヤクシャ | et0000 pantheon table | 2026-11-23 |
| N:pantheon:8 | term | 羅刹神族 | らせつしんぞく | Rasetsushinzoku | Rakshasa | — | — | Atlus spelling of ラクシャーサ | et0000 pantheon table | 2026-11-23 |
| N:pantheon:9 | term | アース神族 | アースしんぞく | Āsushinzoku | Aesir | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:10 | term | ヴァン神族 | ヴァンしんぞく | Vanshinzoku | Vanir | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:11 | term | ダヌー神族 | ダヌーしんぞく | Danūshinzoku | Danu | — | — | the Tuatha De Danann | et0000 pantheon table | 2026-11-23 |
| N:pantheon:12 | term | オリンポス神族 | オリンポスしんぞく | Orinposushinzoku | Olympian | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:13 | term | ティターン神族 | ティターンしんぞく | Titānshinzoku | Titan | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:14 | term | ガイアネス神族 | ガイアネスしんぞく | Gaianesushinzoku | Gaianess | — | — | provisional. Coined word in the source; meaning to confirm from its members | et0000 pantheon table | 2026-11-23 |
| N:pantheon:15 | term | フォーモリア神族 | フォーモリアしんぞく | Fōmoriashinzoku | Fomorian | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:16 | term | ヴィー神族 | ヴィーしんぞく | Vīshinzoku | Viy | — | — | provisional. Slavic group (Leshy, Domovoi, Rusalka); ヴィー taken as Viy | et0000 pantheon table | 2026-11-23 |
| N:pantheon:17 | term | 無し | なし | Nashi | None | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:18 | term | バベル神族 | バベルしんぞく | Baberushinzoku | Babel | — | — | the Babylonian gods, as the source names them | et0000 pantheon table | 2026-11-23 |
| N:pantheon:19 | term | ルイス神族 | ルイスしんぞく | Ruisushinzoku | Lewis | — | — | Lewis Carroll characters (Alice, March Hare, Card Soldier, Jabberwock) | et0000 pantheon table | 2026-11-23 |
| N:pantheon:20 | term | トーテム神族 | トーテムしんぞく | Tōtemushinzoku | Totem | — | — |  | et0000 pantheon table | 2026-11-23 |
| N:pantheon:21 | term | ラー神族 | ラーしんぞく | Rāshinzoku | Ra | — | — | the Egyptian gods | et0000 pantheon table | 2026-11-23 |
| N:pantheon:22 | term | ヤザタ神族 | ヤザタしんぞく | Yazatashinzoku | Yazata | — | — |  | et0000 pantheon table | 2026-11-23 |

## Awakening titles

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:human-title:0 | term | 愚者 | ぐしゃ | Gusha | Fool | — | — | awakening ladder from the tabletop rules | et0000 title table | 2026-11-23 |
| N:human-title:1 | term | 異能者 | いのうしゃ | Inōsha | Gifted | — | — | provisional. One with an uncommon power | et0000 title table | 2026-11-23 |
| N:human-title:2 | term | 覚醒者 | かくせいしゃ | Kakuseisha | Awakened | — | — |  | et0000 title table | 2026-11-23 |
| N:human-title:3 | term | 超人 | ちょうじん | Chōjin | Superhuman | — | — | cut data. Atlus uses "Meta" for the race 超人; this is a title, so it is translated | et0000 title table | 2026-11-23 |
| N:human-title:4 | term | 導師 | どうし | Dōshi | Adept | — | — | cut data. provisional | et0000 title table | 2026-11-23 |
| N:human-title:5 | term | 神人 | しんじん | Shinjin | Demigod | — | — | cut data. provisional | et0000 title table | 2026-11-23 |
| N:human-title:6 | term | 神 | かみ | Kami | God | — | — | cut data | et0000 title table | 2026-11-23 |

## Demons, enemies and party records (object names)

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:object:p2000 | demon | 相馬雪彦 | そうま ゆきひこ | Sōma Yukihiko | Soma Yukihiko | — | — | the hero's name in development; the program replaces it with 葛城 史人 (CH:hero). Kept in case the record is ever shown | p* object records | 2026-11-23 |
| N:object:p2001 | demon | 相馬雪彦＿ | そうま ゆきひこ | Sōma Yukihiko | Soma Yukihiko_ | — | — | second record of the same | p* object records | 2026-11-23 |
| N:object:p2002 | demon | 内海笙子 | うつみ しょうこ | Utsumi Shōko | Utsumi Shoko | — | — | the heroine's name in development; the program replaces it with 橘 由宇香 (CH:yuka) | p* object records | 2026-11-23 |
| N:object:p2003 | demon | 内海笙子＿ | うつみ しょうこ | Utsumi Shōko | Utsumi Shoko_ | — | — | second record of the same | p* object records | 2026-11-23 |
| N:object:p2004 | demon | 飛鳥泪 | あすか るい | Asuka Rui | Asuka Rui | — | — | CH:rui | p* object records | 2026-11-23 |
| N:object:p2005 | demon | 西野義雄 | にしの よしお | Nishino Yoshio | Nishino Yoshio | — | — | CH:nishino | p* object records | 2026-11-23 |
| N:object:p2006 | demon | 早坂達也 | はやさか たつや | Hayasaka Tatsuya | Hayasaka Tatsuya | — | — | CH:hayasaka | p* object records | 2026-11-23 |
| N:object:p2007 | demon | 園田哲也 | そのだ てつや | Sonoda Tetsuya | Sonoda Tetsuya | — | — | CH:sonoda | p* object records | 2026-11-23 |
| N:object:p2008 | demon | 上河公輝 | かみかわ こうき | Kamikawa Kōki | Kamikawa Koki | — | — | CH:kamikawa | p* object records | 2026-11-23 |
| N:object:p2009 | demon | 相馬三四郎 | そうま さんしろう | Sōma Sanshirō | Soma Sanshiro | — | — | CH:sanshiro | p* object records | 2026-11-23 |
| N:object:p200a | demon | 山瀬勇 | やませ いさむ | Yamase Isamu | Yamase Isamu | — | — | CH:yamase | p* object records | 2026-11-23 |
| N:object:p200b | demon | 桐島恵美 | きりしま えみ | Kirishima Emi | Kirishima Emi | — | — | CH:emi. This record writes 恵美; the program and the script write 英美 (logged in the parity manifest) | p* object records | 2026-11-23 |
| N:object:p200c | demon | バーバラ | バーバラ | Bābara | Barbara | — | — |  | p* object records | 2026-11-23 |
| N:object:p200d | demon | ニュートン | ニュートン | Nyūton | Newton | — | — | CH:newton | p* object records | 2026-11-23 |
| N:object:p200e | demon | 山田カズミ | やまだ カズミ | Yamada Kazumi | Yamada Kazumi | — | — | CH:kazumi | p* object records | 2026-11-23 |
| N:object:p200f | demon | 樹海 | じゅかい | Jukai | Jukai | — | — | CH:jukai. Reading unverified | p* object records | 2026-11-23 |
| N:object:p2010 | demon | ノスフェラトゥ | ノスフェラトゥ | Nosuferatu | Nosferatu | — | — |  | p* object records | 2026-11-23 |
| N:object:p2011 | demon | アイ・ボール | アイ・ボール | Ai Bōru | Eye Ball | — | — |  | p* object records | 2026-11-23 |
| N:object:p2012 | demon | ビット・ボール | ビット・ボール | Bitto Bōru | Bit Ball | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2013 | demon | ハイボール | ハイボール | Haibōru | Highball | — | — | a pun on the drink | p* object records | 2026-11-23 |
| N:object:p2014 | demon | Ｔ９３－α | T93α | T93-Α | T93-Alpha | — | — | α and β are not in the half-width font; spelled out | p* object records | 2026-11-23 |
| N:object:p2015 | demon | Ｔ９３－β | T93β | T93-Β | T93-Beta | — | — |  | p* object records | 2026-11-23 |
| N:object:p2016 | demon | インズマス | インズマス | Inzumasu | Innsmouth | — | — | the data writes インズマス here and インスマウス at p20f7; one English form | p* object records | 2026-11-23 |
| N:object:p2017 | demon | ワードック | ワードック | Wādokku | Weredog | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2018 | demon | ワーキャット | ワーキャット | Wākyatto | Werecat | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2019 | demon | ワーウルフ | ワーウルフ | Wāurufu | Werewolf | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p201a | demon | ヴァンピール | ヴァンピール | Vanpīru | Vampir | — | — | the Slavic form, kept apart from ヴァンパイア Vampire | p* object records | 2026-11-23 |
| N:object:p201b | demon | ドッペルゲンガー | ドッペルゲンガー | Dopperugengā | Doppelganger | — | — |  | p* object records | 2026-11-23 |
| N:object:p201c | demon | スライム | スライム | Suraimu | Slime | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p201d | demon | プラズマ・ボール | プラズマ・ボール | Purazuma Bōru | Plasma Ball | — | — |  | p* object records | 2026-11-23 |
| N:object:p201e | demon | クラップスライム | クラップスライム | Kurappusuraimu | Clap Slime | — | — | provisional. クラップ could be clap, crap or crop; check against its picture and description | p* object records | 2026-11-23 |
| N:object:p201f | demon | スプラッター | スプラッター | Supurattā | Splatter | — | — |  | p* object records | 2026-11-23 |
| N:object:p2020 | demon | 大日如来 | だいにちにょらい | Dainichinyorai | Dainichi Nyorai | — | — |  | p* object records | 2026-11-23 |
| N:object:p2021 | demon | バールハダド | バールハダド | Bāruhadado | Baal Hadad | — | — |  | p* object records | 2026-11-23 |
| N:object:p2022 | demon | マルドゥーク | マルドゥーク | Marudūku | Marduk | — | — |  | p* object records | 2026-11-23 |
| N:object:p2023 | demon | ルー | ルー | Rū | Lugh | — | — |  | p* object records | 2026-11-23 |
| N:object:p2024 | demon | アモン | アモン | Amon | Amon | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2025 | demon | カーマ | カーマ | Kāma | Kama | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2026 | demon | イシュタル | イシュタル | Ishutaru | Ishtar | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2027 | demon | アマテラス | アマテラス | Amaterasu | Amaterasu | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2028 | demon | ラクシュミ | ラクシュミ | Rakushumi | Lakshmi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2029 | demon | ウルド | ウルド | Urudo | Urd | — | — |  | p* object records | 2026-11-23 |
| N:object:p202a | demon | ニンフルサグ | ニンフルサグ | Ninfurusagu | Ninhursag | — | — |  | p* object records | 2026-11-23 |
| N:object:p202b | demon | ニケ | ニケ | Nike | Nike | — | — |  | p* object records | 2026-11-23 |
| N:object:p202c | demon | フレイア | フレイア | Fureia | Freya | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p202d | demon | アメノウズメ | アメノウズメ | Amenouzume | Ame-no-Uzume | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p202e | demon | ブリーイッド | ブリーイッド | Burīiddo | Brigid | — | — | the data writes ブリーイッド | p* object records | 2026-11-23 |
| N:object:p202f | demon | スセリヒメ | スセリヒメ | Suserihime | Suseri-Hime | — | — | hyphen as Atlus does for Kikuri-Hime, Kushinada-Hime | p* object records | 2026-11-23 |
| N:object:p2030 | demon | カルキ | カルキ | Karuki | Kalki | — | — |  | p* object records | 2026-11-23 |
| N:object:p2031 | demon | スサノオ | スサノオ | Susanoo | Susano-o | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2032 | demon | アレス | アレス | Aresu | Ares | — | — |  | p* object records | 2026-11-23 |
| N:object:p2033 | demon | 大国主 | おおくにぬし | Ōkuninushi | Okuninushi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2034 | demon | ヤマトタケル | ヤマトタケル | Yamatotakeru | Yamato-Takeru | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2035 | demon | タケミカズチ | タケミカズチ | Takemikazuchi | Take-Mikazuchi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2036 | demon | ピャンカラ | ピャンカラ | Pyankara | Priyankara | — | — | provisional. ピャンカラ, the youngest son of Hariti; Sanskrit spelling as Atlus does. To be shortened if the script plays on the sound | p* object records | 2026-11-23 |
| N:object:p2037 | demon | タケミナカタ | タケミナカタ | Takeminakata | Take-Minakata | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2038 | demon | ハツセオノミコト | ハツセオノミコト | Hatsuseonomikoto | Hatsuseo-no-Mikoto | — | — | short form "Hatsuseo" for the 16-byte name field; -no-Mikoto dropped, as Atlus drops it. Deity not identified | p* object records | 2026-11-23 |
| N:object:p2039 | demon | タヂカラオ | タヂカラオ | Tajikarao | Tajikarao | — | — |  | p* object records | 2026-11-23 |
| N:object:p203a | demon | レミエル | レミエル | Remieru | Remiel | — | — |  | p* object records | 2026-11-23 |
| N:object:p203b | demon | ファニエル | ファニエル | Fanieru | Phanuel | — | — |  | p* object records | 2026-11-23 |
| N:object:p203c | demon | ラファエラ | ラファエラ | Rafaera | Raphaela | — | — | a feminine form, as the data writes it | p* object records | 2026-11-23 |
| N:object:p203d | demon | アブドゥエル | アブドゥエル | Abudueru | Abdiel | — | — | Atlus for アブディエル; the data writes アブドゥエル | p* object records | 2026-11-23 |
| N:object:p203e | demon | ククリヒメ | ククリヒメ | Kukurihime | Kukuri-Hime | — | — | the data writes ククリ; Atlus has Kikuri-Hime for キクリヒメ | p* object records | 2026-11-23 |
| N:object:p203f | demon | ハリティー | ハリティー | Haritī | Hariti | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2040 | demon | アシラト | アシラト | Ashirato | Athirat | — | — | provisional. アシラト, the Ugaritic form of Asherah, fitting the Baal myth; Atlus has Asherah for アシェラト | p* object records | 2026-11-23 |
| N:object:p2041 | demon | ヴェスタ | ヴェスタ | Vesuta | Vesta | — | — |  | p* object records | 2026-11-23 |
| N:object:p2042 | demon | ヘケト | ヘケト | Heketo | Heqet | — | — |  | p* object records | 2026-11-23 |
| N:object:p2043 | demon | チンロン | チンロン | Chinron | Qing Long | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2044 | demon | キングー | キングー | Kingū | Kingu | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2045 | demon | トヨタマヒメ | トヨタマヒメ | Toyotamahime | Toyotama-Hime | — | — |  | p* object records | 2026-11-23 |
| N:object:p2046 | demon | ペクヨン | ペクヨン | Pekuyon | Baek Young | — | — | Atlus (SMT I list) | p* object records | 2026-11-23 |
| N:object:p2047 | demon | カヤノヒメ | カヤノヒメ | Kayanohime | Kaya-no-Hime | — | — |  | p* object records | 2026-11-23 |
| N:object:p2048 | demon | ナムチ | ナムチ | Namuchi | Namuci | — | — | provisional. Taken as the Sanskrit Namuci; could be Onamuchi cut short | p* object records | 2026-11-23 |
| N:object:p2049 | demon | ガルーダ | ガルーダ | Garūda | Garuda | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p204a | demon | 八た烏 | やたがらす | Yatagarasu | Yatagarasu | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p204b | demon | フェニックス | フェニックス | Fenikkusu | Phoenix | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p204c | demon | ジャターユ | ジャターユ | Jatāyu | Jatayu | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p204d | demon | 鳳凰 | ほうおう | Hōō | Feng Huang | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p204e | demon | スパルナ | スパルナ | Suparuna | Suparna | — | — |  | p* object records | 2026-11-23 |
| N:object:p204f | demon | キンシチョウ | キンシチョウ | Kinshichou | Kinshicho | — | — | provisional. 金鵄, the golden kite of Emperor Jinmu, with 鳥 | p* object records | 2026-11-23 |
| N:object:p2050 | demon | バロン | バロン | Baron | Barong | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2051 | demon | ナラシンハ | ナラシンハ | Narashinha | Narasimha | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2052 | demon | 白影 | はくえい | Hakuei | Hakuei | — | — | provisional. Reading and origin unverified | p* object records | 2026-11-23 |
| N:object:p2053 | demon | シーサー | シーサー | Shīsā | Shiisaa | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2054 | demon | 白蛇 | はくじゃ | Hakuja | White Serpent | — | — |  | p* object records | 2026-11-23 |
| N:object:p2055 | demon | アピス | アピス | Apisu | Apis | — | — |  | p* object records | 2026-11-23 |
| N:object:p2056 | demon | 白狐 | びゃっこ | Byakko | White Fox | — | — | translated: Atlus uses Byakko/Baihu for 白虎 | p* object records | 2026-11-23 |
| N:object:p2057 | demon | サラマンダー | サラマンダー | Saramandā | Salamander | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2058 | demon | ウンディーネ | ウンディーネ | Undīne | Undine | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2059 | demon | ノーム | ノーム | Nōmu | Gnome | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p205a | demon | シルフ | シルフ | Shirufu | Sylph | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p205b | demon | ホリーエレメント | ホリーエレメント | Horīeremento | Holy Element | — | — |  | p* object records | 2026-11-23 |
| N:object:p205c | demon | フレイムエレメﾝﾄ | フレイムエレメント | Fureimueremento | Flame Element | — | — |  | p* object records | 2026-11-23 |
| N:object:p205d | demon | アクアエレメント | アクアエレメント | Akuaeremento | Aqua Element | — | — |  | p* object records | 2026-11-23 |
| N:object:p205e | demon | テラエレメント | テラエレメント | Teraeremento | Terra Element | — | — |  | p* object records | 2026-11-23 |
| N:object:p205f | demon | エアロエレメント | エアロエレメント | Earoeremento | Aero Element | — | — |  | p* object records | 2026-11-23 |
| N:object:p2060 | demon | ヴァーチュー | ヴァーチュー | Vāchū | Virtue | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2061 | demon | パワー | パワー | Pawā | Power | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2062 | demon | プリンシパリティ | プリンシパリティ | Purinshipariti | Principality | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2063 | demon | アークエンジェル | アークエンジェル | Ākuenjeru | Archangel | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2064 | demon | ダニエル | ダニエル | Danieru | Daniel | — | — |  | p* object records | 2026-11-23 |
| N:object:p2065 | demon | カシエル | カシエル | Kashieru | Cassiel | — | — |  | p* object records | 2026-11-23 |
| N:object:p2066 | demon | シェムシエル | シェムシエル | Shemushieru | Shamshiel | — | — |  | p* object records | 2026-11-23 |
| N:object:p2067 | demon | エンジェル | エンジェル | Enjeru | Angel | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2068 | demon | ホーリーゴースト | ホーリーゴースト | Hōrīgōsuto | Holy Ghost | — | — |  | p* object records | 2026-11-23 |
| N:object:p2069 | demon | ウォッチャー | ウォッチャー | Wotchā | Watcher | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p206a | demon | モラクス | モラクス | Morakusu | Morax | — | — |  | p* object records | 2026-11-23 |
| N:object:p206b | demon | プルソン | プルソン | Puruson | Purson | — | — |  | p* object records | 2026-11-23 |
| N:object:p206c | demon | ハアゲンティ | ハアゲンティ | Haagenti | Haagenti | — | — |  | p* object records | 2026-11-23 |
| N:object:p206d | demon | ヴェパル | ヴェパル | Veparu | Vepar | — | — |  | p* object records | 2026-11-23 |
| N:object:p206e | demon | フラロウス | フラロウス | Furarousu | Flauros | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p206f | demon | ヴィネ | ヴィネ | Vine | Vine | — | — |  | p* object records | 2026-11-23 |
| N:object:p2070 | demon | フォルネウス | フォルネウス | Foruneusu | Forneus | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2071 | demon | デカラビア | デカラビア | Dekarabia | Decarabia | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2072 | demon | プロケル | プロケル | Purokeru | Procel | — | — |  | p* object records | 2026-11-23 |
| N:object:p2073 | demon | エリゴール | エリゴール | Erigōru | Eligor | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2074 | demon | オリアス | オリアス | Oriasu | Orias | — | — |  | p* object records | 2026-11-23 |
| N:object:p2075 | demon | ヴァピュラ | ヴァピュラ | Vapyura | Vapula | — | — |  | p* object records | 2026-11-23 |
| N:object:p2076 | demon | アバドン | アバドン | Abadon | Abaddon | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2077 | demon | マルコキアス | マルコキアス | Marukokiasu | Marchosias | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2078 | demon | レラジエ | レラジエ | Rerajie | Leraje | — | — |  | p* object records | 2026-11-23 |
| N:object:p2079 | demon | オロバス | オロバス | Orobasu | Orobas | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p207a | demon | ゼパール | ゼパール | Zepāru | Zepar | — | — |  | p* object records | 2026-11-23 |
| N:object:p207b | demon | ブエル | ブエル | Bueru | Buer | — | — |  | p* object records | 2026-11-23 |
| N:object:p207c | demon | ザガン | ザガン | Zagan | Zagan | — | — |  | p* object records | 2026-11-23 |
| N:object:p207d | demon | アムドゥシアス | アムドゥシアス | Amudushiasu | Amdusias | — | — |  | p* object records | 2026-11-23 |
| N:object:p207e | demon | ヴォラク | ヴォラク | Voraku | Volac | — | — |  | p* object records | 2026-11-23 |
| N:object:p207f | demon | ストラス | ストラス | Sutorasu | Stolas | — | — |  | p* object records | 2026-11-23 |
| N:object:p2080 | demon | ヴァレフォール | ヴァレフォール | Varefōru | Valefor | — | — |  | p* object records | 2026-11-23 |
| N:object:p2081 | demon | カイム | カイム | Kaimu | Caim | — | — |  | p* object records | 2026-11-23 |
| N:object:p2082 | demon | ペンドラゴン | ペンドラゴン | Pendoragon | Pendragon | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2083 | demon | ナーガ・カンニャ | ナーガ・カンニャ | Nāga Kannya | Naga Kanya | — | — |  | p* object records | 2026-11-23 |
| N:object:p2084 | demon | ナーガ・ラジャ | ナーガ・ラジャ | Nāga Raja | Naga Raja | — | — | Atlus (current form; Raja Naga in older games) | p* object records | 2026-11-23 |
| N:object:p2085 | demon | ホンロン | ホンロン | Honron | Hong Long | — | — | provisional. Taken as 紅龍; pinyin as Atlus does | p* object records | 2026-11-23 |
| N:object:p2086 | demon | マヤ | マヤ | Maya | Maya | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2087 | demon | 応龍 | おうりゅう | Ōryū | Ying Long | — | — | pinyin as Atlus does for Chinese figures | p* object records | 2026-11-23 |
| N:object:p2088 | demon | ナーギー | ナーギー | Nāgī | Nagi | — | — | a female naga | p* object records | 2026-11-23 |
| N:object:p2089 | demon | ナーガ | ナーガ | Nāga | Naga | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p208a | demon | ノヅチ | ノヅチ | Nozuchi | Nozuchi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p208b | demon | メリジェーヌ | メリジェーヌ | Merijēnu | Melusine | — | — | the data writes メリジェーヌ | p* object records | 2026-11-23 |
| N:object:p208c | demon | ヤト | ヤト | Yato | Yato | — | — |  | p* object records | 2026-11-23 |
| N:object:p208d | demon | モーリアン | モーリアン | Mōrian | Morrigan | — | — |  | p* object records | 2026-11-23 |
| N:object:p208e | demon | ケライノ | ケライノ | Keraino | Celaeno | — | — |  | p* object records | 2026-11-23 |
| N:object:p208f | demon | マッハ | マッハ | Mahha | Macha | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2090 | demon | アエロー | アエロー | Aerō | Aello | — | — |  | p* object records | 2026-11-23 |
| N:object:p2091 | demon | ネヴァン | ネヴァン | Nevan | Nemain | — | — |  | p* object records | 2026-11-23 |
| N:object:p2092 | demon | オキュペテ | オキュペテ | Okyupete | Ocypete | — | — |  | p* object records | 2026-11-23 |
| N:object:p2093 | demon | ポルタゲ | ポルタゲ | Porutage | Podarge | — | — | provisional. The data writes ポルタゲ; taken as the harpy Podarge | p* object records | 2026-11-23 |
| N:object:p2094 | demon | アエロプス | アエロプス | Aeropusu | Aellopus | — | — |  | p* object records | 2026-11-23 |
| N:object:p2095 | demon | ニコトエ | ニコトエ | Nikotoe | Nicothoe | — | — |  | p* object records | 2026-11-23 |
| N:object:p2096 | demon | ハーピー | ハーピー | Hāpī | Harpy | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2097 | demon | ボギーレイヴァン | ボギーレイヴァン | Bogīreivan | Bogey Raven | — | — |  | p* object records | 2026-11-23 |
| N:object:p2098 | demon | タムズ | タムズ | Tamuzu | Tammuz | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2099 | demon | ケルベロス | ケルベロス | Keruberosu | Cerberus | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p209a | demon | ストーンカ | ストーンカ | Sutōnka | Stonka | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p209b | demon | オルトロス | オルトロス | Orutorosu | Orthrus | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p209c | demon | 葛の葉 | くずのは | Kuzunoha | Kuzunoha | — | — |  | p* object records | 2026-11-23 |
| N:object:p209d | demon | ガブリエルの猟犬 | ガブリエルのりょうけん | Gaburierunoryōken | Gabriel's Hound | — | — |  | p* object records | 2026-11-23 |
| N:object:p209e | demon | ケルピー | ケルピー | Kerupī | Kelpie | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p209f | demon | ネコマタ | ネコマタ | Nekomata | Nekomata | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20a0 | demon | カーシー | カーシー | Kāshī | Cu Sith | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20a1 | demon | オサキ狐 | オサキぎつね | Osakigitsune | Osaki-Gitsune | — | — |  | p* object records | 2026-11-23 |
| N:object:p20a2 | demon | オコンキツネ | オコンキツネ | Okonkitsune | Okon-Gitsune | — | — |  | p* object records | 2026-11-23 |
| N:object:p20a3 | demon | ケットシー | ケットシー | Kettoshī | Cait Sith | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20a4 | demon | キツネ | キツネ | Kitsune | Kitsune | — | — |  | p* object records | 2026-11-23 |
| N:object:p20a5 | demon | クダギツネ | クダギツネ | Kudagitsune | Kuda-Gitsune | — | — |  | p* object records | 2026-11-23 |
| N:object:p20a6 | demon | ガネーシャ | ガネーシャ | Ganēsha | Ganesha | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20a7 | demon | ジニー | ジニー | Jinī | Djinn | — | — | Atlus form of the word | p* object records | 2026-11-23 |
| N:object:p20a8 | demon | ペリ | ペリ | Peri | Peri | — | — |  | p* object records | 2026-11-23 |
| N:object:p20a9 | demon | エロス | エロス | Erosu | Eros | — | — |  | p* object records | 2026-11-23 |
| N:object:p20aa | demon | ガンダルヴァ | ガンダルヴァ | Gandaruva | Gandharva | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20ab | demon | クピト | クピト | Kupito | Cupid | — | — |  | p* object records | 2026-11-23 |
| N:object:p20ac | demon | ヴィル | ヴィル | Viru | Vila | — | — |  | p* object records | 2026-11-23 |
| N:object:p20ad | demon | プシュケ | プシュケ | Pushuke | Psyche | — | — |  | p* object records | 2026-11-23 |
| N:object:p20ae | demon | ケウケゲン | ケウケゲン | Keukegen | Keukegen | — | — |  | p* object records | 2026-11-23 |
| N:object:p20af | demon | ヴァンパイア | ヴァンパイア | Vanpaia | Vampire | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b0 | demon | サキュバス | サキュバス | Sakyubasu | Succubus | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b1 | demon | リリム | リリム | Ririmu | Lilim | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b2 | demon | キャク | キャク | Kyaku | Cyak | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b3 | demon | アナーヒータ | アナーヒータ | Anāhīta | Anahita | — | — |  | p* object records | 2026-11-23 |
| N:object:p20b4 | demon | アプサラス | アプサラス | Apusarasu | Apsaras | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b5 | demon | エアリエル | エアリエル | Earieru | Ariel | — | — |  | p* object records | 2026-11-23 |
| N:object:p20b6 | demon | ルサールカ | ルサールカ | Rusāruka | Rusalka | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b7 | demon | アズミ | アズミ | Azumi | Azumi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20b8 | demon | ネレイド | ネレイド | Nereido | Nereid | — | — |  | p* object records | 2026-11-23 |
| N:object:p20b9 | demon | イヒカ | イヒカ | Ihika | Ihika | — | — |  | p* object records | 2026-11-23 |
| N:object:p20ba | demon | ニンフ | ニンフ | Ninfu | Nymph | — | — |  | p* object records | 2026-11-23 |
| N:object:p20bb | demon | マブ | マブ | Mabu | Mab | — | — |  | p* object records | 2026-11-23 |
| N:object:p20bc | demon | クー・フーリン | クー・フーリン | Kū Fūrin | Cu Chulainn | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20bd | demon | トロール | トロール | Torōru | Troll | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20be | demon | タム・リン | タム・リン | Tamu Rin | Tam Lin | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20bf | demon | マベル | マベル | Maberu | Mabel | — | — | provisional. Origin not identified | p* object records | 2026-11-23 |
| N:object:p20c0 | demon | エルフ | エルフ | Erufu | Elf | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20c1 | demon | ホブゴブリン | ホブゴブリン | Hobugoburin | Hobgoblin | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20c2 | demon | ジｬｯｸ･ｵ･ランタン | ジャック・オ・ランタン | Jakku O Rantan | Jack-o'-Lantern | — | — | Atlus (current form; Pyro Jack in older games) | p* object records | 2026-11-23 |
| N:object:p20c3 | demon | ジｬｯｸ･ｵ･フロスト | ジャック・オ・フロスト | Jakku O Furosuto | Jack Frost | — | — | Atlus. The data writes ジャック・オ・フロスト; the series name is used | p* object records | 2026-11-23 |
| N:object:p20c4 | demon | ゴブリン | ゴブリン | Goburin | Goblin | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20c5 | demon | ハイピクシー | ハイピクシー | Haipikushī | High Pixie | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20c6 | demon | レプラホーン | レプラホーン | Repurahōn | Leprechaun | — | — |  | p* object records | 2026-11-23 |
| N:object:p20c7 | demon | ピクシー | ピクシー | Pikushī | Pixie | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20c8 | demon | ウｨル･ｵ･ウｨスプ | ウィル・オ・ウィスプ | Wiru O Wisupu | Will o' Wisp | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20c9 | demon | イグドラシル | イグドラシル | Igudorashiru | Yggdrasil | — | — |  | p* object records | 2026-11-23 |
| N:object:p20ca | demon | アルラウネ | アルラウネ | Aruraune | Alraune | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20cb | demon | ドリアード | ドリアード | Doriādo | Dryad | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20cc | demon | ジプシーローズ | ジプシーローズ | Jipushīrōzu | Gypsy Rose | — | — |  | p* object records | 2026-11-23 |
| N:object:p20cd | demon | ブルーベル | ブルーベル | Burūberu | Bluebell | — | — |  | p* object records | 2026-11-23 |
| N:object:p20ce | demon | プリムローズ | プリムローズ | Purimurōzu | Primrose | — | — |  | p* object records | 2026-11-23 |
| N:object:p20cf | demon | ラマシュトゥ | ラマシュトゥ | Ramashutu | Lamashtu | — | — |  | p* object records | 2026-11-23 |
| N:object:p20d0 | demon | ランダ | ランダ | Randa | Rangda | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d1 | demon | ダーキニー | ダーキニー | Dākinī | Dakini | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d2 | demon | ゴルゴン | ゴルゴン | Gorugon | Gorgon | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d3 | demon | メデューサ | メデューサ | Medyūsa | Medusa | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d4 | demon | ラミア | ラミア | Ramia | Lamia | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d5 | demon | 黄泉醜女 | よもつしこめ | Yomotsushikome | Yomotsu-Shikome | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d6 | demon | ヤクシャ | ヤクシャ | Yakusha | Yaksha | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20d7 | demon | ヤクシニー | ヤクシニー | Yakushinī | Yakshini | — | — | Atlus (current form; Yaksini in older games) | p* object records | 2026-11-23 |
| N:object:p20d8 | demon | ブーダダーマラ | ブーダダーマラ | Būdadāmara | Bhutadamara | — | — |  | p* object records | 2026-11-23 |
| N:object:p20d9 | demon | スパルトイ | スパルトイ | Suparutoi | Spartoi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20da | demon | 護法童子 | ごほうどうじ | Gohōdōji | Goho Doji | — | — |  | p* object records | 2026-11-23 |
| N:object:p20db | demon | 黄泉軍 | よもついくさ | Yomotsuikusa | Yomotsu-Ikusa | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20dc | demon | 酒呑童子 | しゅてんどうじ | Shutendōji | Shuten Doji | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20dd | demon | プルシキ | プルシキ | Purushiki | Purski | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20de | demon | 悪路王 | あくろおう | Akuroō | Akuro-o | — | — | long final o written as Atlus does in Susano-o | p* object records | 2026-11-23 |
| N:object:p20df | demon | ぬりかべ | ぬりかべ | Nurikabe | Nurikabe | — | — |  | p* object records | 2026-11-23 |
| N:object:p20e0 | demon | カワンチャ | カワンチャ | Kawancha | Kwancha | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20e1 | demon | ボギー | ボギー | Bogī | Bogey | — | — |  | p* object records | 2026-11-23 |
| N:object:p20e2 | demon | ジャイアント | ジャイアント | Jaianto | Giant | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20e3 | demon | シレーノス | シレーノス | Shirēnosu | Silenus | — | — |  | p* object records | 2026-11-23 |
| N:object:p20e4 | demon | レーシー | レーシー | Rēshī | Leshy | — | — |  | p* object records | 2026-11-23 |
| N:object:p20e5 | demon | ツチグモ | ツチグモ | Tsuchigumo | Tsuchigumo | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20e6 | demon | ドワーフ | ドワーフ | Dowāfu | Dwarf | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20e7 | demon | フォーン | フォーン | Fōn | Faun | — | — |  | p* object records | 2026-11-23 |
| N:object:p20e8 | demon | サトゥルヌス | サトゥルヌス | Saturunusu | Saturnus | — | — |  | p* object records | 2026-11-23 |
| N:object:p20e9 | demon | コボルト | コボルト | Koboruto | Kobold | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20ea | demon | ドモヴォイ | ドモヴォイ | Domovoi | Domovoi | — | — |  | p* object records | 2026-11-23 |
| N:object:p20eb | demon | ノッカー | ノッカー | Nokkā | Knocker | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20ec | demon | ブラウニー | ブラウニー | Buraunī | Brownie | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20ed | demon | アドニス | アドニス | Adonisu | Adonis | — | — | CH:adonis | p* object records | 2026-11-23 |
| N:object:p20ee | demon | 悪魔生徒アキラ | あくませいと アキラ | Akumaseito Akira | Demon Student Akira | — | — | short form "Demon Kid Akira" for the 16-byte name field; students of Seijo Academy turned into demons | p* object records | 2026-11-23 |
| N:object:p20ef | demon | 悪魔生徒ヒロコ | あくませいと ヒロコ | Akumaseito Hiroko | Demon Student Hiroko | — | — | short form "Demon Kid Hiroko" for the 16-byte name field | p* object records | 2026-11-23 |
| N:object:p20f0 | demon | 悪魔生徒ヨシオ | あくませいと ヨシオ | Akumaseito Yoshio | Demon Student Yoshio | — | — | short form "Demon Kid Yoshio" for the 16-byte name field | p* object records | 2026-11-23 |
| N:object:p20f1 | demon | 悪魔生徒ミキ | あくませいと ミキ | Akumaseito Miki | Demon Student Miki | — | — | short form "Demon Kid Miki" for the 16-byte name field | p* object records | 2026-11-23 |
| N:object:p20f2 | demon | ヴァンピール | ヴァンピール | Vanpīru | Vampir | — | — |  | p* object records | 2026-11-23 |
| N:object:p20f3 | demon | アドニス | アドニス | Adonisu | Adonis | — | — |  | p* object records | 2026-11-23 |
| N:object:p20f4 | demon | アドニス | アドニス | Adonisu | Adonis | — | — |  | p* object records | 2026-11-23 |
| N:object:p20f5 | demon | アドニス | アドニス | Adonisu | Adonis | — | — |  | p* object records | 2026-11-23 |
| N:object:p20f6 | demon | 母子合体悪魔人 | ぼしがったいあくまじん | Boshigattaiakumajin | Mother-Child Fusion | — | — | short form "Mother and Child" for the 16-byte name field; provisional. A mother and child fused into one half-demon (悪魔人, T:akumajin) | p* object records | 2026-11-23 |
| N:object:p20f7 | demon | インスマウス | インスマウス | Insumausu | Innsmouth | — | — |  | p* object records | 2026-11-23 |
| N:object:p20f8 | demon | アリス | アリス | Arisu | Alice | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20f9 | demon | 三月うさぎ | さんがつうさぎ | Sangatsūsagi | March Hare | — | — |  | p* object records | 2026-11-23 |
| N:object:p20fa | demon | トランプ兵 | トランプへい | Toranpuhei | Card Soldier | — | — |  | p* object records | 2026-11-23 |
| N:object:p20fb | demon | アルラウネ | アルラウネ | Aruraune | Alraune | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20fc | demon | ワーウルフ | ワーウルフ | Wāurufu | Werewolf | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20fd | demon | ワーウルフ | ワーウルフ | Wāurufu | Werewolf | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20fe | demon | ワーキャット | ワーキャット | Wākyatto | Werecat | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p20ff | demon | ワードック | ワードック | Wādokku | Weredog | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2100 | demon | ガーディアン | ガーディアン | Gādian | Guardian | — | — |  | p* object records | 2026-11-23 |
| N:object:p2101 | demon | シストラム | シストラム | Shisutoramu | Sistrum | — | — |  | p* object records | 2026-11-23 |
| N:object:p2102 | demon | クラレ | クラレ | Kurare | Curare | — | — |  | p* object records | 2026-11-23 |
| N:object:p2103 | demon | タランテラ | タランテラ | Tarantera | Tarantella | — | — |  | p* object records | 2026-11-23 |
| N:object:p2104 | demon | バール兵 | バールへい | Bāruhei | Baal Soldier | — | — |  | p* object records | 2026-11-23 |
| N:object:p2105 | demon | 処刑ライダー | しょけいライダー | Shokeiraidā | Death Rider | — | — | Atlus (SMT I) | p* object records | 2026-11-23 |
| N:object:p2106 | demon | クランキー | クランキー | Kurankī | Cranky | — | — |  | p* object records | 2026-11-23 |
| N:object:p2107 | demon | インテリペリ | インテリペリ | Interiperi | Interiperi | — | — | provisional. Coined name not understood yet; romanised | p* object records | 2026-11-23 |
| N:object:p2108 | demon | ハイウェイスター | ハイウェイスター | Haiweisutā | Highway Star | — | — |  | p* object records | 2026-11-23 |
| N:object:p2109 | demon | パンクス | パンクス | Pankusu | Punks | — | — |  | p* object records | 2026-11-23 |
| N:object:p210a | demon | ジャンキー | ジャンキー | Jankī | Junkie | — | — |  | p* object records | 2026-11-23 |
| N:object:p210b | demon | リュティナント | リュティナント | Ryutinanto | Lieutenant | — | — |  | p* object records | 2026-11-23 |
| N:object:p210c | demon | サージェント | サージェント | Sājento | Sergeant | — | — |  | p* object records | 2026-11-23 |
| N:object:p210d | demon | レジスタンス | レジスタンス | Rejisutansu | Resistance | — | — |  | p* object records | 2026-11-23 |
| N:object:p210e | demon | ダークネス | ダークネス | Dākunesu | Darkness | — | — |  | p* object records | 2026-11-23 |
| N:object:p210f | demon | ブラックウーズ | ブラックウーズ | Burakkuūzu | Black Ooze | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2110 | demon | ゴールデンスラｲﾑ | ゴールデンスライム | Gōrudensuraimu | Golden Slime | — | — |  | p* object records | 2026-11-23 |
| N:object:p2111 | demon | フォッグ | フォッグ | Foggu | Fog | — | — |  | p* object records | 2026-11-23 |
| N:object:p2112 | demon | スプラッター | スプラッター | Supurattā | Splatter | — | — |  | p* object records | 2026-11-23 |
| N:object:p2113 | demon | クリッター | クリッター | Kurittā | Critter | — | — |  | p* object records | 2026-11-23 |
| N:object:p2114 | demon | プラズマ・ボール | プラズマ・ボール | Purazuma Bōru | Plasma Ball | — | — |  | p* object records | 2026-11-23 |
| N:object:p2115 | demon | クラップスライム | クラップスライム | Kurappusuraimu | Clap Slime | — | — | provisional (see p201e) | p* object records | 2026-11-23 |
| N:object:p2116 | demon | スライム | スライム | Suraimu | Slime | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2117 | demon | ドッペルゲンガー | ドッペルゲンガー | Dopperugengā | Doppelganger | — | — |  | p* object records | 2026-11-23 |
| N:object:p2118 | demon | クリスティーン | クリスティーン | Kurisutīn | Christine | — | — |  | p* object records | 2026-11-23 |
| N:object:p2119 | demon | ボーンゴーレム | ボーンゴーレム | Bōngōremu | Bone Golem | — | — |  | p* object records | 2026-11-23 |
| N:object:p211a | demon | Ｔ９３－β | T93β | T93-Β | T93-Beta | — | — |  | p* object records | 2026-11-23 |
| N:object:p211b | demon | Ｔ９２－β | T92β | T92-Β | T92-Beta | — | — |  | p* object records | 2026-11-23 |
| N:object:p211c | demon | Ｔ９３－α | T93α | T93-Α | T93-Alpha | — | — |  | p* object records | 2026-11-23 |
| N:object:p211d | demon | Ｔ９２－α | T92α | T92-Α | T92-Alpha | — | — |  | p* object records | 2026-11-23 |
| N:object:p211e | demon | ハイボール | ハイボール | Haibōru | Highball | — | — |  | p* object records | 2026-11-23 |
| N:object:p211f | demon | ゲートロボット | ゲートロボット | Gētorobotto | Gate Robot | — | — |  | p* object records | 2026-11-23 |
| N:object:p2120 | demon | ビット・ボール | ビット・ボール | Bitto Bōru | Bit Ball | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2121 | demon | アイ・ボール | アイ・ボール | Ai Bōru | Eye Ball | — | — |  | p* object records | 2026-11-23 |
| N:object:p2122 | demon | レギオン | レギオン | Region | Legion | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2123 | demon | ファントム | ファントム | Fantomu | Phantom | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2124 | demon | ピシャーチャ | ピシャーチャ | Pishācha | Pisaca | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2125 | demon | ラルウァイ | ラルウァイ | Raruuai | Larvae | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2126 | demon | 色情因縁霊 | しきじょういんねんれい | Shikijōinnenrei | Lustbound Spirit | — | — | a ghost held by the karma of lust | p* object records | 2026-11-23 |
| N:object:p2127 | demon | レムルース | レムルース | Remurūsu | Lemur | — | — | Atlus (SMT I list) | p* object records | 2026-11-23 |
| N:object:p2128 | demon | エンティティー | エンティティー | Entitī | Entity | — | — |  | p* object records | 2026-11-23 |
| N:object:p2129 | demon | たくろうび | たくろうび | Takurōbi | Takurobi | — | — | a ghost fire of Japanese folklore | p* object records | 2026-11-23 |
| N:object:p212a | demon | 地縛霊 | じばくれい | Jibakurei | Earthbound Ghost | — | — |  | p* object records | 2026-11-23 |
| N:object:p212b | demon | 浮遊霊 | ふゆうれい | Fuyūrei | Wandering Ghost | — | — |  | p* object records | 2026-11-23 |
| N:object:p212c | demon | 鬼火 | おにび | Onibi | Onibi | — | — |  | p* object records | 2026-11-23 |
| N:object:p212d | demon | ポルターガイスト | ポルターガイスト | Porutāgaisuto | Poltergeist | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p212e | demon | スタンパー | スタンパー | Sutanpā | Stamper | — | — |  | p* object records | 2026-11-23 |
| N:object:p212f | demon | コープス | コープス | Kōpusu | Corpse | — | — | Atlus (SMT IV; Corpses elsewhere) | p* object records | 2026-11-23 |
| N:object:p2130 | demon | バタリオン | バタリオン | Batarion | Battalion | — | — |  | p* object records | 2026-11-23 |
| N:object:p2131 | demon | ゾンビミックス | ゾンビミックス | Zonbimikkusu | Zombie Mix | — | — |  | p* object records | 2026-11-23 |
| N:object:p2132 | demon | ボディコニアン | ボディコニアン | Bodikonian | Bodyconian | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2133 | demon | マミーデッド | マミーデッド | Mamīdeddo | Mummy Dead | — | — |  | p* object records | 2026-11-23 |
| N:object:p2134 | demon | クリスピーデッド | クリスピーデッド | Kurisupīdeddo | Crispy Dead | — | — |  | p* object records | 2026-11-23 |
| N:object:p2135 | demon | シーゾンビ | シーゾンビ | Shīzonbi | Sea Zombie | — | — |  | p* object records | 2026-11-23 |
| N:object:p2136 | demon | ゾンビ | ゾンビ | Zonbi | Zombie | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2137 | demon | 死んだ女 | しんだおんな | Shindaonna | Dead Woman | — | — |  | p* object records | 2026-11-23 |
| N:object:p2138 | demon | 死んだ男 | しんだおとこ | Shindaotoko | Dead Man | — | — |  | p* object records | 2026-11-23 |
| N:object:p2139 | demon | ノスフェラトゥ | ノスフェラトゥ | Nosuferatu | Nosferatu | — | — |  | p* object records | 2026-11-23 |
| N:object:p213a | demon | グーラー | グーラー | Gūrā | Ghula | — | — | provisional. グーラー taken as the female ghoul | p* object records | 2026-11-23 |
| N:object:p213b | demon | マンイーター | マンイーター | Man'ītā | Man Eater | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p213c | demon | ヴェータラ | ヴェータラ | Vētara | Vetala | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p213d | demon | ナイトストーカー | ナイトストーカー | Naitosutōkā | Night Stalker | — | — |  | p* object records | 2026-11-23 |
| N:object:p213e | demon | ハクマ･ブ･トゥー | ハクマ・ブ・トゥー | Hakuma Bu Tū | Hakuma Bu Tu | — | — | provisional. Origin not identified; romanised | p* object records | 2026-11-23 |
| N:object:p213f | demon | カルヤカー | カルヤカー | Karuyakā | Kalu Yaka | — | — | Sinhalese demon, spelled like Atlus Sanni Yaka | p* object records | 2026-11-23 |
| N:object:p2140 | demon | スケルトン | スケルトン | Sukeruton | Skeleton | — | — |  | p* object records | 2026-11-23 |
| N:object:p2141 | demon | リリーヤカー | リリーヤカー | Rirīyakā | Riri Yaka | — | — | Sinhalese demon | p* object records | 2026-11-23 |
| N:object:p2142 | demon | ガキ | ガキ | Gaki | Preta | — | — | Atlus for ガキ | p* object records | 2026-11-23 |
| N:object:p2143 | demon | ギリメカラ | ギリメカラ | Girimekara | Girimekhala | — | — | Atlus (current form; Girimehkala in older games) | p* object records | 2026-11-23 |
| N:object:p2144 | demon | ラクシャーサ | ラクシャーサ | Rakushāsa | Rakshasa | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2145 | demon | ウェンディゴ | ウェンディゴ | Wendigo | Wendigo | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2146 | demon | 牛鬼 | うしおに | Ushioni | Ushi-Oni | — | — |  | p* object records | 2026-11-23 |
| N:object:p2147 | demon | オーガ | オーガ | Ōga | Ogre | — | — |  | p* object records | 2026-11-23 |
| N:object:p2148 | demon | ラケー | ラケー | Rakē | Lakhe | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2149 | demon | 天逆神 | あまのざこ | Amanozako | Amanozako | — | — | provisional. Atlus has Amanozako for アマノザコ; reading of 天逆神 unverified | p* object records | 2026-11-23 |
| N:object:p214a | demon | オークチーフ | オークチーフ | Ōkuchīfu | Orc Chief | — | — |  | p* object records | 2026-11-23 |
| N:object:p214b | demon | レッドキャップ | レッドキャップ | Reddokyappu | Redcap | — | — |  | p* object records | 2026-11-23 |
| N:object:p214c | demon | バーベガジ | バーベガジ | Bābegaji | Barbegazi | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p214d | demon | オーク | オーク | Ōku | Orc | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p214e | demon | グレムリン | グレムリン | Guremurin | Gremlin | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p214f | demon | ダークウィロー | ダークウィロー | Dākuwirō | Dark Willow | — | — |  | p* object records | 2026-11-23 |
| N:object:p2150 | demon | マンドラゴラ？ | マンドラゴラ? | Mandoragora? | Mandragora? | — | — | the question mark is in the data | p* object records | 2026-11-23 |
| N:object:p2151 | demon | ベヒモス | ベヒモス | Behimosu | Behemoth | — | — |  | p* object records | 2026-11-23 |
| N:object:p2152 | demon | ハンババ | ハンババ | Hanbaba | Humbaba | — | — |  | p* object records | 2026-11-23 |
| N:object:p2153 | demon | マンティコア | マンティコア | Mantikoa | Manticore | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2154 | demon | ナラギリ | ナラギリ | Naragiri | Nalagiri | — | — |  | p* object records | 2026-11-23 |
| N:object:p2155 | demon | ガルム | ガルム | Garumu | Garm | — | — |  | p* object records | 2026-11-23 |
| N:object:p2156 | demon | ヌエ | ヌエ | Nue | Nue | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2157 | demon | ヘルハウンド | ヘルハウンド | Heruhaundo | Hellhound | — | — |  | p* object records | 2026-11-23 |
| N:object:p2158 | demon | アペプ | アペプ | Apepu | Apep | — | — |  | p* object records | 2026-11-23 |
| N:object:p2159 | demon | ファンタキャット | ファンタキャット | Fantakyatto | Phanta Cat | — | — | provisional | p* object records | 2026-11-23 |
| N:object:p215a | demon | ボギードッグ | ボギードッグ | Bogīdoggu | Bogey Dog | — | — |  | p* object records | 2026-11-23 |
| N:object:p215b | demon | グルル・ヤクシャ | グルル・ヤクシャ | Gururu Yakusha | Gurulu Yaksha | — | — | Gurulu is the current Atlus form of グルル | p* object records | 2026-11-23 |
| N:object:p215c | demon | モルト | モルト | Moruto | Mort | — | — | provisional. モルト; also the skill モルト召喚 | p* object records | 2026-11-23 |
| N:object:p215d | demon | アトロポス | アトロポス | Atoroposu | Atropos | — | — |  | p* object records | 2026-11-23 |
| N:object:p215e | demon | ラケシス | ラケシス | Rakeshisu | Lachesis | — | — |  | p* object records | 2026-11-23 |
| N:object:p215f | demon | ロト | ロト | Roto | Clotho | — | — | provisional. The data writes ロト; taken as クロト, the third Fate beside Atropos and Lachesis (logged in the parity manifest) | p* object records | 2026-11-23 |
| N:object:p2160 | demon | フリアエ | フリアエ | Furiae | Furiae | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2161 | demon | ウィプリ | ウィプリ | Wipuri | Wipri | — | — | provisional. Origin not identified; romanised. One candidate: the Slavic vampire upyr (ウプイリ in Japanese) | p* object records | 2026-11-23 |
| N:object:p2162 | demon | チョンチョン | チョンチョン | Chonchon | Chonchon | — | — |  | p* object records | 2026-11-23 |
| N:object:p2163 | demon | ラドン | ラドン | Radon | Ladon | — | — |  | p* object records | 2026-11-23 |
| N:object:p2164 | demon | バジリスク | バジリスク | Bajirisuku | Basilisk | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2165 | demon | ピュトン | ピュトン | Pyuton | Python | — | — |  | p* object records | 2026-11-23 |
| N:object:p2166 | demon | コカトリス | コカトリス | Kokatorisu | Cockatrice | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2167 | demon | ワイバーン | ワイバーン | Waibān | Wyvern | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2168 | demon | ジャバウォーク | ジャバウォーク | Jabawōku | Jabberwock | — | — |  | p* object records | 2026-11-23 |
| N:object:p2169 | demon | ワイアーム | ワイアーム | Waiāmu | Wyrm | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p216a | demon | ワーム | ワーム | Wāmu | Worm | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p216b | demon | イカズチ | イカズチ | Ikazuchi | Ikazuchi | — | — |  | p* object records | 2026-11-23 |
| N:object:p216c | demon | アバドンズ | アバドンズ | Abadonzu | Abaddons | — | — | the swarm of Abaddon | p* object records | 2026-11-23 |
| N:object:p216d | demon | ベルゼブブの下僕 | ベルゼブブのげぼく | Beruzebubunogeboku | Beelzebub's Thrall | — | — | short form "Beelzebub Thrall" for the 16-byte name field | p* object records | 2026-11-23 |
| N:object:p216e | demon | 式神 | しきがみ | Shikigami | Shikigami | — | — |  | p* object records | 2026-11-23 |
| N:object:p216f | demon | インプ | インプ | Inpu | Imp | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2170 | demon | ナアス蝿 | ナアスばえ | Nāsubae | Nasu Fly | — | — | Nasu, the corpse demon of Zoroastrian lore, which comes in the shape of a fly | p* object records | 2026-11-23 |
| N:object:p2171 | demon | ファミリア | ファミリア | Famiria | Familiar | — | — |  | p* object records | 2026-11-23 |
| N:object:p2172 | demon | ムールムール | ムールムール | Mūrumūru | Murmur | — | — | CH:murmur | p* object records | 2026-11-23 |
| N:object:p2173 | demon | ムールムール | ムールムール | Mūrumūru | Murmur | — | — |  | p* object records | 2026-11-23 |
| N:object:p2174 | demon | ダンタリオンⅢ | ダンタリオンIII | DantarionIII | Dantalian III | — | — |  | p* object records | 2026-11-23 |
| N:object:p2175 | demon | オセ | オセ | Ose | Ose | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2176 | demon | アロケン | アロケン | Aroken | Alloces | — | — |  | p* object records | 2026-11-23 |
| N:object:p2177 | demon | ダンタリオンⅡ | ダンタリオンII | DantarionII | Dantalian II | — | — |  | p* object records | 2026-11-23 |
| N:object:p2178 | demon | アイム | アイム | Aimu | Aim | — | — |  | p* object records | 2026-11-23 |
| N:object:p2179 | demon | ブネ | ブネ | Bune | Bune | — | — |  | p* object records | 2026-11-23 |
| N:object:p217a | demon | イポス | イポス | Iposu | Ipos | — | — |  | p* object records | 2026-11-23 |
| N:object:p217b | demon | ベリス | ベリス | Berisu | Berith | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p217c | demon | ボティス | ボティス | Botisu | Botis | — | — |  | p* object records | 2026-11-23 |
| N:object:p217d | demon | サブナック | サブナック | Sabunakku | Sabnock | — | — |  | p* object records | 2026-11-23 |
| N:object:p217e | demon | シトリー | シトリー | Shitorī | Sytry | — | — | Atlus (SMT I list) | p* object records | 2026-11-23 |
| N:object:p217f | demon | マルバス | マルバス | Marubasu | Marbas | — | — |  | p* object records | 2026-11-23 |
| N:object:p2180 | demon | ハルパス | ハルパス | Harupasu | Halphas | — | — |  | p* object records | 2026-11-23 |
| N:object:p2181 | demon | ダンタリオン | ダンタリオン | Dantarion | Dantalian | — | — | Atlus (SMT IV); CH:dantalian | p* object records | 2026-11-23 |
| N:object:p2182 | demon | アンドラス | アンドラス | Andorasu | Andras | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2183 | demon | ガミジン | ガミジン | Gamijin | Gamigin | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2184 | demon | ラウム | ラウム | Raumu | Raum | — | — |  | p* object records | 2026-11-23 |
| N:object:p2185 | demon | マルファス | マルファス | Marufasu | Malphas | — | — |  | p* object records | 2026-11-23 |
| N:object:p2186 | demon | ポイズンドラゴン | ポイズンドラゴン | Poizundoragon | Poison Dragon | — | — |  | p* object records | 2026-11-23 |
| N:object:p2187 | demon | ファイアドラゴン | ファイアドラゴン | Faiadoragon | Fire Dragon | — | — |  | p* object records | 2026-11-23 |
| N:object:p2188 | demon | スカイドラゴン | スカイドラゴン | Sukaidoragon | Sky Dragon | — | — |  | p* object records | 2026-11-23 |
| N:object:p2189 | demon | アースドラゴン | アースドラゴン | Āsudoragon | Earth Dragon | — | — |  | p* object records | 2026-11-23 |
| N:object:p218a | demon | オロバス | オロバス | Orobasu | Orobas | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p218b | demon | アンドラス | アンドラス | Andorasu | Andras | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p218c | demon | フリーザー | フリーザー | Furīzā | Freezer | — | — |  | p* object records | 2026-11-23 |
| N:object:p218d | demon | ライカンスロープ | ライカンスロープ | Raikansurōpu | Lycanthrope | — | — |  | p* object records | 2026-11-23 |
| N:object:p218e | demon | ライオンヘッド | ライオンヘッド | Raionheddo | Lionhead | — | — |  | p* object records | 2026-11-23 |
| N:object:p218f | demon | ヘルドッグ | ヘルドッグ | Herudoggu | Hell Dog | — | — |  | p* object records | 2026-11-23 |
| N:object:p2190 | demon | アンデッド | アンデッド | Andeddo | Undead | — | — |  | p* object records | 2026-11-23 |
| N:object:p2191 | demon | ブギーマン | ブギーマン | Bugīman | Boogeyman | — | — |  | p* object records | 2026-11-23 |
| N:object:p2192 | demon | イヴルスピリット | イヴルスピリット | Ivurusupiritto | Evil Spirit | — | — |  | p* object records | 2026-11-23 |
| N:object:p2193 | demon | マイナーデヴィル | マイナーデヴィル | Mainādeviru | Minor Devil | — | — |  | p* object records | 2026-11-23 |
| N:object:p2194 | demon | メッセンジャー | メッセンジャー | Messenjā | Messenger | — | — |  | p* object records | 2026-11-23 |
| N:object:p2195 | demon | クトゥグアー | クトゥグアー | Kutuguā | Cthugha | — | — |  | p* object records | 2026-11-23 |
| N:object:p2196 | demon | アザトート | アザトート | Azatōto | Azathoth | — | — |  | p* object records | 2026-11-23 |
| N:object:p2197 | demon | モロク | モロク | Moroku | Moloch | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p2198 | demon | イトハカ | イトハカ | Itohaka | Ithaqua | — | — |  | p* object records | 2026-11-23 |
| N:object:p2199 | demon | バール | バール | Bāru | Baal | — | — | Atlus: バール/バアル is Baal, バエル is Bael | p* object records | 2026-11-23 |
| N:object:p219a | demon | アスタルテ | アスタルテ | Asutarute | Astarte | — | — |  | p* object records | 2026-11-23 |
| N:object:p219b | demon | ベルフェゴール | ベルフェゴール | Berufegōru | Belphegor | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p219c | demon | バルベリス | バルベリス | Baruberisu | Balberith | — | — |  | p* object records | 2026-11-23 |
| N:object:p219d | demon | バエル | バエル | Baeru | Bael | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p219e | demon | バールゼフォン | バールゼフォン | Bāruzefon | Baal Zephon | — | — |  | p* object records | 2026-11-23 |
| N:object:p219f | demon | イシュタル | イシュタル | Ishutaru | Ishtar | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p21a0 | demon | アシラト | アシラト | Ashirato | Athirat | — | — | provisional (see p2040) | p* object records | 2026-11-23 |
| N:object:p21a1 | demon | モラクス | モラクス | Morakusu | Morax | — | — |  | p* object records | 2026-11-23 |
| N:object:p21a2 | demon | ハアゲンティ | ハアゲンティ | Haagenti | Haagenti | — | — |  | p* object records | 2026-11-23 |
| N:object:p21a3 | demon | ヴェパル | ヴェパル | Veparu | Vepar | — | — |  | p* object records | 2026-11-23 |
| N:object:p21a4 | demon | ヴェパル | ヴェパル | Veparu | Vepar | — | — |  | p* object records | 2026-11-23 |
| N:object:p21a5 | demon | デカラビア | デカラビア | Dekarabia | Decarabia | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p21a6 | demon | アバドン | アバドン | Abadon | Abaddon | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p21a7 | demon | レラジエ | レラジエ | Rerajie | Leraje | — | — |  | p* object records | 2026-11-23 |
| N:object:p21a8 | demon | ラマシュトゥ | ラマシュトゥ | Ramashutu | Lamashtu | — | — |  | p* object records | 2026-11-23 |
| N:object:p21a9 | demon | オセ | オセ | Ose | Ose | — | — | Atlus | p* object records | 2026-11-23 |
| N:object:p21aa | demon | アイム | アイム | Aimu | Aim | — | — |  | p* object records | 2026-11-23 |
| N:object:p21ab | demon | イポス | イポス | Iposu | Ipos | — | — |  | p* object records | 2026-11-23 |
| N:object:p21ac | demon | アスタルテ | アスタルテ | Asutarute | Astarte | — | — |  | p* object records | 2026-11-23 |
| N:object:p21ad | demon | 豊饒の山羊 | ほうじょうのやぎ | Hōjōnoyagi | Goat of Plenty | — | — |  | p* object records | 2026-11-23 |
| N:object:p21ae | demon | 満月の犬 | まんげつのいぬ | Mangetsunoinu | Full Moon Dog | — | — |  | p* object records | 2026-11-23 |
| N:object:p21af | demon | 新月の犬 | しんげつのいぬ | Shingetsunoinu | New Moon Dog | — | — |  | p* object records | 2026-11-23 |

## Magic and skills

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:skill:0 | skill | 攻撃無し | こうげきなし | Kōgekinashi | No Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:1 | skill | 剣攻撃 | けんこうげき | Kenkōgeki | Sword Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:2 | skill | 攻撃 | こうげき | Kōgeki | Attack | — | — | unarmed | et0004 skill table | 2026-11-23 |
| N:skill:3 | skill | ハンドガン | ハンドガン | Handogan | Handgun | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:4 | skill | マシンガン | マシンガン | Mashingan | Machine Gun | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:5 | skill | 襲撃 | しゅうげき | Shūgeki | Assault | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:6 | skill | 鈍器攻撃 | どんきこうげき | Donkikōgeki | Blunt Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:7 | skill | 突き攻撃 | つきこうげき | Tsukikōgeki | Thrust Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:8 | skill | 鞭攻撃 | むちこうげき | Muchikōgeki | Whip Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:9 | skill | ショットガン | ショットガン | Shottogan | Shotgun | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:10 | skill | レーザーガン | レーザーガン | Rēzāgan | Laser Gun | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:11 | skill | 攻撃11 | こうげき11 | Kōgeki11 | Attack 11 | — | — | unused | et0004 skill table | 2026-11-23 |
| N:skill:12 | skill | 攻撃12 | こうげき12 | Kōgeki12 | Attack 12 | — | — | unused | et0004 skill table | 2026-11-23 |
| N:skill:13 | skill | 攻撃13 | こうげき13 | Kōgeki13 | Attack 13 | — | — | unused | et0004 skill table | 2026-11-23 |
| N:skill:14 | skill | 攻撃14 | こうげき14 | Kōgeki14 | Attack 14 | — | — | unused | et0004 skill table | 2026-11-23 |
| N:skill:15 | skill | 攻撃15 | こうげき15 | Kōgeki15 | Attack 15 | — | — | unused | et0004 skill table | 2026-11-23 |
| N:skill:16 | skill | アギ | アギ | Agi | Agi | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:17 | skill | アギラオ | アギラオ | Agirao | Agilao | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:18 | skill | アギラオン | アギラオン | Agiraon | Agilaon | — | — | tier of this game; letter rules | et0004 skill table | 2026-11-23 |
| N:skill:19 | skill | アギダイオン | アギダイオン | Agidaion | Agidyon | — | — | tier of this game (アギダイオン, not Atlus アギダイン Agidyne); letter rules | et0004 skill table | 2026-11-23 |
| N:skill:20 | skill | マハアギ | マハアギ | Mahaagi | Maragi | — | — | Atlus for マハラギ; this game writes マハアギ for the same spell | et0004 skill table | 2026-11-23 |
| N:skill:21 | skill | マハアギラ | マハアギラ | Mahaagira | Maragila | — | — | provisional. マハアギラ; letter rules | et0004 skill table | 2026-11-23 |
| N:skill:22 | skill | マハラギオン | マハラギオン | Maharagion | Maragion | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:23 | skill | アギヤード | アギヤード | Agiyādo | Agiyard | — | — | provisional. A carpet of fire that burns until the battle ends | et0004 skill table | 2026-11-23 |
| N:skill:24 | skill | ザン | ザン | Zan | Zan | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:25 | skill | ザンマ | ザンマ | Zanma | Zanma | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:26 | skill | ザンマオン | ザンマオン | Zanmaon | Zanmaon | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:27 | skill | ザンダイオン | ザンダイオン | Zandaion | Zandyon | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:28 | skill | マハザン | マハザン | Mahazan | Mazan | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:29 | skill | マハザンマ | マハザンマ | Mahazanma | Mazanma | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:30 | skill | マハザンマオン | マハザンマオン | Mahazanmaon | Mazanmaon | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:31 | skill | ダーム | ダーム | Dāmu | Dahm | — | — | provisional. ダーム, the explosion family of this game; romanised | et0004 skill table | 2026-11-23 |
| N:skill:32 | skill | ダムド | ダムド | Damudo | Damdo | — | — | provisional. ダムド | et0004 skill table | 2026-11-23 |
| N:skill:33 | skill | ダムドーラ | ダムドーラ | Damudōra | Damdola | — | — | provisional. ダムドーラ | et0004 skill table | 2026-11-23 |
| N:skill:34 | skill | ダムドラオン | ダムドラオン | Damudoraon | Damdolaon | — | — | provisional. ダムドラオン | et0004 skill table | 2026-11-23 |
| N:skill:35 | skill | ジオ | ジオ | Jio | Zio | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:36 | skill | ジオラ | ジオラ | Jiora | Ziola | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:37 | skill | ジオンガ | ジオンガ | Jionga | Zionga | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:38 | skill | ジオンダイン | ジオンダイン | Jiondain | Ziondyne | — | — | letter rules (ジオンダイン) | et0004 skill table | 2026-11-23 |
| N:skill:39 | skill | マハジオ | マハジオ | Mahajio | Mazio | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:40 | skill | マハジオラ | マハジオラ | Mahajiora | Maziola | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:41 | skill | マハジオンガ | マハジオンガ | Mahajionga | Mazionga | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:42 | skill | ブフ | ブフ | Bufu | Bufu | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:43 | skill | ブフーラ | ブフーラ | Bufūra | Bufula | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:44 | skill | ブフラオン | ブフラオン | Bufuraon | Bufulaon | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:45 | skill | ブフダイオン | ブフダイオン | Bufudaion | Bufudyon | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:46 | skill | マハーブフ | マハーブフ | Mahābufu | Mabufu | — | — | Atlus (the data writes マハーブフ, as SMT I does) | et0004 skill table | 2026-11-23 |
| N:skill:47 | skill | マハブフーラ | マハブフーラ | Mahabufūra | Mabufula | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:48 | skill | マハブフラオン | マハブフラオン | Mahabufuraon | Mabufulaon | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:49 | skill | ハリハラ | ハリハラ | Harihara | Harihara | — | — | holy damage to evil beings | et0004 skill table | 2026-11-23 |
| N:skill:50 | skill | ハンマ | ハンマ | Hanma | Hama | — | — | Atlus (SMT I renders ハンマ as Hama when no ハマ exists beside it) | et0004 skill table | 2026-11-23 |
| N:skill:51 | skill | マハンマ | マハンマ | Mahanma | Mahama | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:52 | skill | メギ | メギ | Megi | Megi | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:53 | skill | メギド | メギド | Megido | Megido | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:54 | skill | メギドラオン | メギドラオン | Megidoraon | Megidolaon | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:55 | skill | エリコ | エリコ | Eriko | Jericho | — | — | エリコ is the Japanese name of Jericho | et0004 skill table | 2026-11-23 |
| N:skill:56 | skill | デムドエル | デムドエル | Demudoeru | Demdoel | — | — | provisional. A dark barrier against holy magic; romanised | et0004 skill table | 2026-11-23 |
| N:skill:57 | skill | ハピルマ | ハピルマ | Hapiruma | Hapirma | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:58 | skill | プリンパ | プリンパ | Purinpa | Pulinpa | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:59 | skill | ドルミナー | ドルミナー | Doruminā | Dormina | — | — | Atlus (here it hits several enemies) | et0004 skill table | 2026-11-23 |
| N:skill:60 | skill | ドルミン | ドルミン | Dorumin | Dormin | — | — | one enemy; letter rules | et0004 skill table | 2026-11-23 |
| N:skill:61 | skill | マリンカリン | マリンカリン | Marinkarin | Marin Karin | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:62 | skill | マカトランダ | マカトランダ | Makatoranda | Makatranda | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:63 | skill | マカジャマ | マカジャマ | Makajama | Makajam | — | — | Atlus (SMT I form; Makajama in Strange Journey) | et0004 skill table | 2026-11-23 |
| N:skill:64 | skill | シバブー | シバブー | Shibabū | Shibaboo | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:65 | skill | マシバーハ | マシバーハ | Mashibāha | Mashibaha | — | — | provisional. Binds many; romanised | et0004 skill table | 2026-11-23 |
| N:skill:66 | skill | イルモラ | イルモラ | Irumora | Ilmora | — | — | provisional. The イル- spells are the illusion family | et0004 skill table | 2026-11-23 |
| N:skill:67 | skill | ベリアー | ベリアー | Beriā | Beria | — | — | provisional. Turns the target's HP into the caster's MP; romanised | et0004 skill table | 2026-11-23 |
| N:skill:68 | skill | タラフー | タラフー | Tarafū | Tarafoo | — | — | formed on Atlus Tentarafoo | et0004 skill table | 2026-11-23 |
| N:skill:69 | skill | テンタラフー | テンタラフー | Tentarafū | Tentarafoo | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:70 | skill | ムド | ムド | Mudo | Mudo | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:71 | skill | ムドオン | ムドオン | Mudoon | Mudoon | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:72 | skill | ムズス | ムズス | Muzusu | Muzus | — | — | provisional. Curse and damage; romanised | et0004 skill table | 2026-11-23 |
| N:skill:73 | skill | ムズダム | ムズダム | Muzudamu | Muzdam | — | — | provisional. The same on many | et0004 skill table | 2026-11-23 |
| N:skill:74 | skill | ダラピス | ダラピス | Darapisu | Dalapis | — | — | provisional. Petrifies one enemy; romanised | et0004 skill table | 2026-11-23 |
| N:skill:75 | skill | デサマン | デサマン | Desaman | Desummon | — | — | デサマン read as de + summon: the description says it makes a demon withdraw | et0004 skill table | 2026-11-23 |
| N:skill:76 | skill | マハデサマン | マハデサマン | Mahadesaman | Madesummon | — | — | マハ- = Ma-; see skill 75 | et0004 skill table | 2026-11-23 |
| N:skill:77 | skill | テトラザン | テトラザン | Tetorazan | Tetrazan | — | — | a wind barrier against shooting | et0004 skill table | 2026-11-23 |
| N:skill:78 | skill | トランジオ | トランジオ | Toranjio | Tranzio | — | — | cancels electric magic on the field | et0004 skill table | 2026-11-23 |
| N:skill:79 | skill | タルンダ | タルンダ | Tarunda | Tarunda | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:80 | skill | スクンダ | スクンダ | Sukunda | Sukunda | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:81 | skill | ラクンダ | ラクンダ | Rakunda | Rakunda | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:82 | skill | マカンダ | マカンダ | Makanda | Makanda | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:83 | skill | タルカジャ | タルカジャ | Tarukaja | Tarukaja | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:84 | skill | スクカジャ | スクカジャ | Sukukaja | Sukukaja | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:85 | skill | ラクカジャ | ラクカジャ | Rakukaja | Rakukaja | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:86 | skill | マカカジャ | マカカジャ | Makakaja | Makakaja | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:87 | skill | マホロギ | マホロギ | Mahorogi | Mahorogi | — | — | provisional. A personal barrier: no magic in or out; romanised | et0004 skill table | 2026-11-23 |
| N:skill:88 | skill | デカジャ | デカジャ | Dekaja | Dekaja | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:89 | skill | テトラジャ | テトラジャ | Tetoraja | Tetraja | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:90 | skill | テトラ | テトラ | Tetora | Tetra | — | — | a barrier against every attack, for one ally | et0004 skill table | 2026-11-23 |
| N:skill:91 | skill | マカラカーン | マカラカーン | Makarakān | Makarakarn | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:92 | skill | テトラカーン | テトラカーン | Tetorakān | Tetrakarn | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:93 | skill | ノエルエム | ノエルエム | Noeruemu | Noelem | — | — | provisional. Darkness that blinds; romanised | et0004 skill table | 2026-11-23 |
| N:skill:94 | skill | イルク | イルク | Iruku | Iluk | — | — | provisional. Makes the caster hard to hit; illusion family | et0004 skill table | 2026-11-23 |
| N:skill:95 | skill | イルシオ | イルシオ | Irushio | Illusio | — | — | イルシオ read as Latin illusio: creates a phantom of the caster | et0004 skill table | 2026-11-23 |
| N:skill:96 | skill | マハプリンパ | マハプリンパ | Mahapurinpa | Mapulinpa | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:97 | skill | デイル | デイル | Deiru | Deil | — | — | provisional. Clears every illusion | et0004 skill table | 2026-11-23 |
| N:skill:98 | skill | マグラ | マグラ | Magura | Magra | — | — | provisional. A black hole that swallows shots and magic; romanised | et0004 skill table | 2026-11-23 |
| N:skill:99 | skill | ディ | ディ | Di | Di | — | — | the lowest tier of the Dia family in this game | et0004 skill table | 2026-11-23 |
| N:skill:100 | skill | ディア | ディア | Dia | Dia | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:101 | skill | ディアラマ | ディアラマ | Diarama | Diarama | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:102 | skill | ディアラハン | ディアラハン | Diarahan | Diarahan | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:103 | skill | ディマール | ディマール | Dimāru | Dimar | — | — | provisional. Heals and cures mind ailments, poison, paralysis and stun; romanised | et0004 skill table | 2026-11-23 |
| N:skill:104 | skill | メディ | メディ | Medi | Medi | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:105 | skill | メディア | メディア | Media | Media | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:106 | skill | メディアラマ | メディアラマ | Mediarama | Mediarama | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:107 | skill | メディアラハン | メディアラハン | Mediarahan | Mediarahan | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:108 | skill | ポズムディ | ポズムディ | Pozumudi | Posumudi | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:109 | skill | パララディ | パララディ | Pararadi | Paraladi | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:110 | skill | ペトラディ | ペトラディ | Petoradi | Petradi | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:111 | skill | カトラディ | カトラディ | Katoradi | Katradi | — | — | provisional. Frees from every curse; romanised | et0004 skill table | 2026-11-23 |
| N:skill:112 | skill | リカーム | リカーム | Rikāmu | Recarm | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:113 | skill | サマリカーム | サマリカーム | Samarikāmu | Samarecarm | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:114 | skill | リカームドラ | リカームドラ | Rikāmudora | Recarmdra | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:115 | skill | パトラ | パトラ | Patora | Patra | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:116 | skill | ペンパトラ | ペンパトラ | Penpatora | Penpatra | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:117 | skill | マカトラ | マカトラ | Makatora | Makatora | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:118 | skill | デクロス | デクロス | Dekurosu | Declose | — | — | frees sealed magic ("Close" was the old Atlus name of the Mute ailment) | et0004 skill table | 2026-11-23 |
| N:skill:119 | skill | デシバブー | デシバブー | Deshibabū | Deshibaboo | — | — | frees from Bind; formed on Shibaboo | et0004 skill table | 2026-11-23 |
| N:skill:120 | skill | エストマ | エストマ | Esutoma | Estoma | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:121 | skill | トラエスト | トラエスト | Toraesuto | Traesto | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:122 | skill | トラポート | トラポート | Torapōto | Traport | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:123 | skill | トラフーリ | トラフーリ | Torafūri | Trafuri | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:124 | skill | サマパトラ | サマパトラ | Samapatora | Samapatra | — | — | letter rules | et0004 skill table | 2026-11-23 |
| N:skill:125 | skill | サバトマ | サバトマ | Sabatoma | Sabatoma | — | — | Atlus (SMT I form; Sabbatma in Strange Journey) | et0004 skill table | 2026-11-23 |
| N:skill:126 | skill | エルボースマッシュ | エルボースマッシュ | Erubōsumasshu | Elbow Smash | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:127 | skill | ニーキック | ニーキック | Nīkikku | Knee Kick | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:128 | skill | ファーント | ファーント | Fānto | Lunge | — | — | the data writes ファーント (the fencing fente); described as a thrust | et0004 skill table | 2026-11-23 |
| N:skill:129 | skill | ダブルアタック | ダブルアタック | Daburuatakku | Double Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:130 | skill | ディザーム | ディザーム | Dizāmu | Disarm | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:131 | skill | ロッククラッシャー | ロッククラッシャー | Rokkukurasshā | Rock Crusher | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:132 | skill | ブレイドストーム | ブレイドストーム | Bureidosutōmu | Blade Storm | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:133 | skill | トリプルアタック | トリプルアタック | Toripuruatakku | Triple Attack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:134 | skill | グランドクロス | グランドクロス | Gurandokurosu | Grand Cross | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:135 | skill | ファイナルジャッジ | ファイナルジャッジ | Fainarujajji | Final Judgment | — | — | ファイナルジャッジ | et0004 skill table | 2026-11-23 |
| N:skill:136 | skill | 幸せの歌 | しあわせのうた | Shiawasenōta | Joy Song | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:137 | skill | 狂った歌 | くるったうた | Kuruttauta | Mad Song | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:138 | skill | 子守り歌 | こもりうた | Komoriuta | Lullaby | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:139 | skill | 破壊の歌 | はかいのうた | Hakainōta | Ruin Song | — | — | a song sung unbearably off key | et0004 skill table | 2026-11-23 |
| N:skill:140 | skill | 魅惑の歌 | みわくのうた | Miwakunōta | Charm Song | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:141 | skill | 炎の壁 | ほのおのかべ | Honōnokabe | Fire Wall | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:142 | skill | ファイアブレス | ファイアブレス | Faiaburesu | Fire Breath | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:143 | skill | 火だるま | ひだるま | Hidaruma | Blazing Body | — | — | sets itself on fire and rams | et0004 skill table | 2026-11-23 |
| N:skill:144 | skill | ブレイズブレス | ブレイズブレス | Bureizuburesu | Blaze Breath | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:145 | skill | 円月殺法 | えんげつさっぽう | Engetsusappō | Full Moon Slash | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:146 | skill | 飛燕の剣 | ひえんのけん | Hiennoken | Swallow Blade | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:147 | skill | 剣の舞 | つるぎのまい | Tsuruginomai | Sword Dance | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:148 | skill | 朧の太刀 | おぼろのたち | Oboronotachi | Haze Blade | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:149 | skill | 燕返し | つばめがえし | Tsubamegaeshi | Swallow Reversal | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:150 | skill | 武者車 | むしゃぐるま | Mushaguruma | Warrior's Wheel | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:151 | skill | 両刃切り | もろはぎり | Morohagiri | Double-Edged Cut | — | — | hurts the user too | et0004 skill table | 2026-11-23 |
| N:skill:152 | skill | 睡夢剣 | すいむけん | Suimuken | Slumber Blade | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:153 | skill | 真空切り | しんくうぎり | Shinkūgiri | Vacuum Slash | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:154 | skill | 必殺兜割り | ひっさつかぶとわり | Hissatsukabutowari | Helm Splitter | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:155 | skill | 霊すすりの太刀 | たますすりのたち | Tamasusurinotachi | Soul Drinker | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:156 | skill | 臥竜刹 | がりゅうせつ | Garyūsetsu | Crouching Dragon | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:157 | skill | 飛竜刹 | ひりゅうせつ | Hiryūsetsu | Soaring Dragon | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:158 | skill | バーニンガー | バーニンガー | Bāningā | Burninger | — | — | program skill; coined name kept | et0004 skill table | 2026-11-23 |
| N:skill:159 | skill | エレキンガー | エレキンガー | Erekingā | Elekinger | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:160 | skill | マイティクイット | マイティクイット | Maitikuitto | Mighty Quit | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:161 | skill | フローズナー | フローズナー | Furōzunā | Frozener | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:162 | skill | ホリーライツ | ホリーライツ | Horīraitsu | Holy Lights | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:163 | skill | ダークサイダー | ダークサイダー | Dākusaidā | Darksider | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:164 | skill | デビルマスター | デビルマスター | Debirumasutā | Devil Master | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:165 | skill | デビルイレース | デビルイレース | Debiruirēsu | Devil Erase | — | — | program skill | et0004 skill table | 2026-11-23 |
| N:skill:166 | skill | デスタッチ | デスタッチ | Desutatchi | Deathtouch | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:167 | skill | イビルアイズ | イビルアイズ | Ibiruaizu | Evil Eyes | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:168 | skill | グラムアイズ | グラムアイズ | Guramuaizu | Glamour Eyes | — | — | グラムアイズ | et0004 skill table | 2026-11-23 |
| N:skill:169 | skill | 呪いの言葉 | のろいのことば | Noroinokotoba | Cursed Words | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:170 | skill | 汚し言 | けがしごと | Kegashigoto | Blasphemy | — | — | words that defile the gods | et0004 skill table | 2026-11-23 |
| N:skill:171 | skill | アイフォース | アイフォース | Aifōsu | Eye Force | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:172 | skill | 嘲笑 | ちょうしょう | Chōshō | Mockery | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:173 | skill | ポゼッション | ポゼッション | Pozesshon | Possession | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:174 | skill | デスハンド | デスハンド | Desuhando | Death Hand | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:175 | skill | パララアイ | パララアイ | Pararaai | Paral Eyes | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:176 | skill | 不気味な手かざし | ぶきみなてかざし | Bukiminatekazashi | Eerie Palm | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:177 | skill | ヴァンプ | ヴァンプ | Vanpu | Vamp | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:178 | skill | 悪魔のキス | あくまのキス | Akumanokisu | Devil's Kiss | — | — | Atlus (SMT I) | et0004 skill table | 2026-11-23 |
| N:skill:179 | skill | 悪魔のキス | あくまのキス | Akumanokisu | Devil's Kiss | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:180 | skill | ペトラアイ | ペトラアイ | Petoraai | Petra Eyes | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:181 | skill | デビルスマイル | デビルスマイル | Debirusumairu | Evil Smile | — | — | Atlus for デビルスマイル | et0004 skill table | 2026-11-23 |
| N:skill:182 | skill | 死の吸引 | しのきゅういん | Shinokyūin | Deadly Drain | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:183 | skill | 唸る | うなる | Unaru | Growl | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:184 | skill | 咬みつき | かみつき | Kamitsuki | Feral Bite | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:185 | skill | ひっかき | ひっかき | Hikkaki | Feral Claw | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:186 | skill | 体当たり | たいあたり | Taiatari | Tackle | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:187 | skill | キーイング | キーイング | Kīingu | Keening | — | — | a dreadful cry | et0004 skill table | 2026-11-23 |
| N:skill:188 | skill | ハウリング | ハウリング | Hauringu | Howling | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:189 | skill | 必殺技 | ひっさつわざ | Hissatsuwaza | Finisher | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:190 | skill | 目つぶし | めつぶし | Metsubushi | Sand Toss | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:191 | skill | 毒針 | どくばり | Dokubari | Toxic Sting | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:192 | skill | つくも針 | つくもばり | Tsukumobari | Needle Rush | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:193 | skill | 麻痺針 | まひばり | Mahibari | Stun Needle | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:194 | skill | 電撃 | でんげき | Dengeki | Shock | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:195 | skill | 水の壁 | みずのかべ | Mizunokabe | Water Wall | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:196 | skill | 守る | まもる | Mamoru | Guard | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:197 | skill | 盾 | たて | Tate | Shield | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:198 | skill | 薙ぎ払い | なぎはらい | Nagiharai | Sweep | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:199 | skill | カウンタアタック | カウンタアタック | Kauntaatakku | Counterattack | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:200 | skill | 切り込み | きりこみ | Kirikomi | All-Out Slash | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:201 | skill | 回転切り | かいてんぎり | Kaitengiri | Spinning Slash | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:202 | skill | パニックボイス | パニックボイス | Panikkuboisu | Panic Voice | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:203 | skill | バーサーキング | バーサーキング | Bāsākingu | Berserking | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:204 | skill | 地獄突き | じごくづき | Jigokuzuki | Hell Thrust | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:205 | skill | 押しつぶし | おしつぶし | Oshitsubushi | Squash | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:206 | skill | 暴れまわり | あばれまわり | Abaremawari | Rampage | — | — | Atlus has "Berserk" in SMT I; changed to keep it apart from the Berserk condition | et0004 skill table | 2026-11-23 |
| N:skill:207 | skill | テール | テール | Tēru | Tail | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:208 | skill | 鉤爪 | かぎづめ | Kagizume | Talons | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:209 | skill | 羽ばたき | はばたき | Habataki | Wing Flap | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:210 | skill | 大羽ばたき | おおはばたき | Ōhabataki | Great Wing Flap | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:211 | skill | ネコパンチ | ネコパンチ | Nekopanchi | Cat Punch | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:212 | skill | ネコキック | ネコキック | Nekokikku | Cat Kick | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:213 | skill | 手刀 | しゅとう | Shutō | Knifehand | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:214 | skill | 掌底 | しょうてい | Shōtei | Palm Strike | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:215 | skill | 息長法 | おきながほう | Okinagahō | Deep Breathing | — | — | a breathing art that restores HP | et0004 skill table | 2026-11-23 |
| N:skill:216 | skill | 六破羅 | ろっぱら | Roppara | Roppara | — | — | provisional. A flurry of open-hand slaps; name kept. The reading may be Rokuhara, on the model of 六波羅 (the six perfections), with 破 for 波 | et0004 skill table | 2026-11-23 |
| N:skill:217 | skill | 烈魄斬鬼 | れっぱくざんき | Reppakuzanki | Oni Slayer | — | — | provisional. A shout-blow that reaches far enemies | et0004 skill table | 2026-11-23 |
| N:skill:218 | skill | 影縛り | かげしばり | Kageshibari | Shadow Bind | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:219 | skill | 影切り | かげきり | Kagekiri | Shadow Cut | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:220 | skill | 陰滅波 | いんめつは | Inmetsuha | Yin Wave | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:221 | skill | 陽斬波 | ようざんは | Yōzanha | Yang Wave | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:222 | skill | 甘い息 | あまいいき | Amaiiki | Sweet Breath | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:223 | skill | 毒咬みつき | どくかみつき | Dokukamitsuki | Venom Bite | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:224 | skill | フォッグブレス | フォッグブレス | Fogguburesu | Fog Breath | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:225 | skill | 毒ひっかき | どくひっかき | Dokuhikkaki | Venom Claw | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:226 | skill | 麻痺咬みつき | まひかみつき | Mahikamitsuki | Stun Bite | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:227 | skill | ポイズンブレス | ポイズンブレス | Poizunburesu | Poison Breath | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:228 | skill | 麻痺ひっかき | まひひっかき | Mahihikkaki | Stun Claw | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:229 | skill | 石化咬みつき | せきかかみつき | Sekikakamitsuki | Stone Bite | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:230 | skill | フリーズガス | フリーズガス | Furīzugasu | Freeze Gas | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:231 | skill | アイスブレス | アイスブレス | Aisuburesu | Ice Breath | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:232 | skill | ハッピーステップ | ハッピーステップ | Happīsuteppu | Happy Step | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:233 | skill | ダンスダンス | ダンスダンス | Dansudansu | Dance Dance | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:234 | skill | フェアリーボルト | フェアリーボルト | Fearīboruto | Fairy Bolt | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:235 | skill | セクシーダンス | セクシーダンス | Sekushīdansu | Sexy Dance | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:236 | skill | ダンスマカブル | ダンスマカブル | Dansumakaburu | Danse Macabre | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:237 | skill | うろうろする | うろうろする | Urōrosuru | Wander | — | — | enemy behaviour | et0004 skill table | 2026-11-23 |
| N:skill:238 | skill | 警告 | けいこく | Keikoku | Warning | — | — | enemy behaviour | et0004 skill table | 2026-11-23 |
| N:skill:239 | skill | 瞬間移動 | しゅんかんいどう | Shunkan'idō | Teleport | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:240 | skill | 逃げる | にげる | Nigeru | Escape | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:241 | skill | 仲魔を呼ぶ | なかまをよぶ | Nakamaoyobu | Call Ally | — | — | Atlus | et0004 skill table | 2026-11-23 |
| N:skill:242 | skill | 自爆 | じばく | Jibaku | Self-Destruct | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:243 | skill | 分裂 | ぶんれつ | Bunretsu | Split | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:244 | skill | ノスフェラン | ノスフェラン | Nosuferan | Nosferan | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:245 | skill | エレキチャージ | エレキチャージ | Erekichāji | Elec Charge | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:246 | skill | スタンプ | スタンプ | Sutanpu | Stamp | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:247 | skill | ボンブ | ボンブ | Bonbu | Bomb | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:248 | skill | ブレインシェイカー | ブレインシェイカー | Bureinsheikā | Brain Shaker | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:249 | skill | 糸 | いと | Ito | Thread | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:250 | skill | 自己回復 | じこかいふく | Jikokaifuku | Self-Recovery | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:251 | skill | 餓鬼玉 | がきだま | Gakidama | Preta Orb | — | — | Preta is Atlus for ガキ; also the item N:item:78 | et0004 skill table | 2026-11-23 |
| N:skill:252 | skill | 混乱する | こんらんする | Konransuru | Self-Panic | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:253 | skill | 悪魔の笑い | あくまのわらい | Akumanowarai | Devil's Laugh | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:254 | skill | うすら笑い | うすらわらい | Usurawarai | Smirk | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:255 | skill | あくび | あくび | Akubi | Yawn | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:256 | skill | 高笑い | たかわらい | Takawarai | Cackle | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:257 | skill | トルネード | トルネード | Torunēdo | Tornado | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:258 | skill | アクアカッター | アクアカッター | Akuakattā | Aqua Cutter | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:259 | skill | ソニックアラーム | ソニックアラーム | Sonikkuarāmu | Sonic Alarm | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:260 | skill | ムーンウィーパー | ムーンウィーパー | Mūn'wīpā | Moon Weeper | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:261 | skill | 炎の羽ばたき | ほのおのはばたき | Honōnohabataki | Fire Wing Flap | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:262 | skill | 魔矢 | まや | Maya | Magic Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:263 | skill | 睡夢矢 | すいむや | Suimuya | Slumber Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:264 | skill | 火魔矢 | かまや | Kamaya | Fire Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:265 | skill | 破魔矢 | はまや | Hamaya | Expel Arrow | — | — | 破魔 is Expel in Atlus terms | et0004 skill table | 2026-11-23 |
| N:skill:266 | skill | 降魔矢 | ごうまや | Gōmaya | Quelling Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:267 | skill | 咒言滅殺矢 | じゅごんめっさつや | Jugonmessatsuya | Death Curse Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:268 | skill | アローアモーレ | アローアモーレ | Arōamōre | Arrow Amore | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:269 | skill | 目をつぶる | めをつぶる | Meotsuburu | Close Eyes | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:270 | skill | 融合 | ゆうごう | Yūgō | Merge | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:271 | skill | 消える | きえる | Kieru | Vanish | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:272 | skill | 消化液 | しょうかえき | Shōkaeki | Digestive Acid | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:273 | skill | ネクロマン | ネクロマン | Nekuroman | Necroman | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:274 | skill | ゾンビバイツ | ゾンビバイツ | Zonbibaitsu | Zombie Bite | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:275 | skill | バブルアワー | バブルアワー | Baburuawā | Bubble Hour | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:276 | skill | ポイズンガス | ポイズンガス | Poizungasu | Poison Gas | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:277 | skill | 行動予知 | こうどうよち | Kōdōyochi | Foresight | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:278 | skill | 分身 | ぶんしん | Bunshin | Double | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:279 | skill | 蛇走り | へびばしり | Hebibashiri | Serpent Lash | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:280 | skill | 蛇の舞 | へびのまい | Hebinomai | Serpent Dance | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:281 | skill | フロッグタン | フロッグタン | Furoggutan | Frog Tongue | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:282 | skill | サイコブラスト | サイコブラスト | Saikoburasuto | Psycho Blast | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:283 | skill | バッドドライヴ | バッドドライヴ | Baddodoraivu | Bad Drive | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:284 | skill | モルト召喚 | モルトしょうかん | Morutoshōkan | Summon Mort | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:285 | skill | 腐乱の矢 | ふらんのや | Furannoya | Rot Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:286 | skill | 不治呪縛 | ふじじゅばく | Fujijubaku | Incurable Curse | — | — | turns healing magic into damage | et0004 skill table | 2026-11-23 |
| N:skill:287 | skill | 貫く矢 | つらぬくや | Tsuranukuya | Piercing Arrow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:288 | skill | 五月雨矢 | さみだれや | Samidareya | Arrow Rain | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:289 | skill | 火炎牙 | かえんが | Kaenga | Flame Fang | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:290 | skill | バーニング | バーニング | Bāningu | Burning | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:291 | skill | 女神の微笑み | めがみのほほえみ | Megaminohohoemi | Goddess's Smile | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:292 | skill | 煉獄刃 | れんごくじん | Rengokujin | Purgatory Blade | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:293 | skill | ヴェノムブロー | ヴェノムブロー | Venomuburō | Venom Blow | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:294 | skill | 槍雷 | そうらい | Sōrai | Thunder Spear | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:295 | skill | 断頭剣 | だんとうけん | Dantōken | Beheading Blade | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:296 | skill | 一の槍 | いちのやり | Ichinoyari | First Spear | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:297 | skill | 天鎚 | てんつい | Tentsui | Heaven's Hammer | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:298 | skill | 十言神咒 | とことのかじり | Tokotonokajiri | Tokoto-no-Kajiri | — | — | the ten-word divine spell given by Amaterasu; kept in Japanese | et0004 skill table | 2026-11-23 |
| N:skill:299 | skill | シザーハンド | シザーハンド | Shizāhando | Scissorhand | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:300 | skill | 白犬の舌 | しろいぬのした | Shiroinunoshita | White Dog's Tongue | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:301 | skill | 黒犬の舌 | くろいぬのした | Kuroinunoshita | Black Dog's Tongue | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:302 | skill | 茨の鞭 | いばらのむち | Ibaranomuchi | Thorn Whip | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:303 | skill | 黄金の手 | おうごんのて | Ōgonnote | Golden Hand | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:304 | skill | 超羽ばたき | ちょうはばたき | Chōhabataki | Super Wing Flap | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:305 | skill | テンペスト | テンペスト | Tenpesuto | Tempest | — | — |  | et0004 skill table | 2026-11-23 |
| N:skill:306 | skill | サクリファイアー | サクリファイアー | Sakurifaiā | Sacrifire | — | — | coined: sacrifice and fire | et0004 skill table | 2026-11-23 |
| N:skill:307 | skill | 聖王剣 | せいおうけん | Seiōken | Holy King's Sword | — | — | 聖王 is Holy King (T:seiou) | et0004 skill table | 2026-11-23 |
| N:skill:308 | skill | アクアピラー | アクアピラー | Akuapirā | Aqua Pillar | — | — |  | et0004 skill table | 2026-11-23 |

## Items and equipment

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:item:1 | item | 傷薬 | きずぐすり | Kizugusuri | Medicine | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:2 | item | レーション | レーション | Rēshon | Ration | — | — |  | et0001 item table | 2026-11-23 |
| N:item:3 | item | 傷薬セット | きずぐすりセット | Kizugusurisetto | Medicine Kit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:4 | item | ポイズノンＸ | ポイズノンX | PoizunonX | Poisonon X | — | — |  | et0001 item table | 2026-11-23 |
| N:item:5 | item | ディスパラＡ | ディスパラA | DisuparaA | Dispara A | — | — |  | et0001 item table | 2026-11-23 |
| N:item:6 | item | アドレナリンＣ | アドレナリンC | AdorenarinC | Adrenaline C | — | — |  | et0001 item table | 2026-11-23 |
| N:item:7 | item | ストロングモカ | ストロングモカ | Sutorongumoka | Strong Mocha | — | — |  | et0001 item table | 2026-11-23 |
| N:item:8 | item | チャームザップα | チャームザップα | Chāmuzappuα | Charm Zap Alpha | — | — | α is not in the half-width font; spelled out | et0001 item table | 2026-11-23 |
| N:item:9 | item | レーションパック | レーションパック | Rēshonpakku | Ration Pack | — | — |  | et0001 item table | 2026-11-23 |
| N:item:10 | item | グラスホッパー | グラスホッパー | Gurasuhoppā | Grasshopper | — | — |  | et0001 item table | 2026-11-23 |
| N:item:11 | item | エクトプラズム | エクトプラズム | Ekutopurazumu | Ectoplasm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:12 | item | マジカルハーブ | マジカルハーブ | Majikaruhābu | Magical Herb | — | — |  | et0001 item table | 2026-11-23 |
| N:item:13 | item | いのち | いのち | Inochi | Inochi | — | — | a real sweet from Aomori; name kept | et0001 item table | 2026-11-23 |
| N:item:14 | item | おたべ | おたべ | Otabe | Otabe | — | — | a real Kyoto sweet (raw yatsuhashi); name kept | et0001 item table | 2026-11-23 |
| N:item:15 | item | リジェネレイト７ | リジェネレイト7 | Rijenereito7 | Regenerate 7 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:16 | item | ナイルの水 | ナイルのみず | Nairunomizu | Nile Water | — | — |  | et0001 item table | 2026-11-23 |
| N:item:17 | item | オイスターＺ | オイスターZ | OisutāZ | Oyster Z | — | — |  | et0001 item table | 2026-11-23 |
| N:item:18 | item | 甘露玉 | かんろだま | Kanrodama | Nectar Drop | — | — |  | et0001 item table | 2026-11-23 |
| N:item:19 | item | まゆつば | まゆつば | Mayutsuba | Mayutsuba | — | — | 眉唾: wetting the eyebrows so as not to be tricked; clears hallucination. Kept in Japanese, the description explains it | et0001 item table | 2026-11-23 |
| N:item:20 | item | 救急医療キット | きゅうきゅういりょうキット | Kyūkyūiryōkitto | First Aid Kit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:21 | item | チョコブラウニー | チョコブラウニー | Chokoburaunī | Choco Brownie | — | — |  | et0001 item table | 2026-11-23 |
| N:item:22 | item | 蜂蜜ケーキ | はちみつケーキ | Hachimitsukēki | Honey Cake | — | — |  | et0001 item table | 2026-11-23 |
| N:item:23 | item | マッスルドリンコ | マッスルドリンコ | Massurudorinko | Muscle Drink | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:24 | item | 金丹 | きんたん | Kintan | Kintan | — | — | the Taoist golden elixir | et0001 item table | 2026-11-23 |
| N:item:25 | item | 宝玉 | ほうぎょく | Hōgyoku | Bead | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:26 | item | エンゼルヘアー | エンゼルヘアー | Enzeruheā | Angel Hair | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:27 | item | 聖酒菊娘 | せいしゅ きくむすめ | Seishu Kikumusume | Kikumusume Sake | — | — |  | et0001 item table | 2026-11-23 |
| N:item:28 | item | 聖酒鬼殺し | せいしゅ おにごろし | Seishu Onigoroshi | Onigoroshi Sake | — | — |  | et0001 item table | 2026-11-23 |
| N:item:29 | item | ブレインウォッシャー | ブレインウォッシャー | Burein'wosshā | Brainwasher | — | — |  | et0001 item table | 2026-11-23 |
| N:item:30 | item | 八戒山 | はっかいさん | Hakkaisan | Hakkaisan | — | — | a pun on the sake brand 八海山, written with 八戒 (the eight precepts it makes a monk break) | et0001 item table | 2026-11-23 |
| N:item:31 | item | イヒカの黒焼き | イヒカのくろやき | Ihikanokuroyaki | Charred Ihika | — | — |  | et0001 item table | 2026-11-23 |
| N:item:32 | item | 銘酒魔界降臨 | めいしゅ まかいこうりん | Meishu Makaikōrin | Makai Korin Sake | — | — | a famed sake, "the demon world descends" | et0001 item table | 2026-11-23 |
| N:item:33 | item | 櫛名田の酒甕 | くしなだのさかがめ | Kushinadanosakagame | Kushinada's Jar | — | — |  | et0001 item table | 2026-11-23 |
| N:item:34 | item | 魔石 | ませき | Maseki | Life Stone | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:35 | item | ソーマ | ソーマ | Sōma | Soma | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:36 | item | ソーマの杯 | ソーマのさかずき | Sōmanosakazuki | Cup of Soma | — | — |  | et0001 item table | 2026-11-23 |
| N:item:37 | item | 消火カプセル | しょうかカプセル | Shōkakapuseru | Extinguisher | — | — |  | et0001 item table | 2026-11-23 |
| N:item:38 | item | アンチドートＰ | アンチドートP | AnchidōtoP | Antidote P | — | — |  | et0001 item table | 2026-11-23 |
| N:item:39 | item | アンチドートＰＰ | アンチドートPP | AnchidōtoPP | Antidote PP | — | — |  | et0001 item table | 2026-11-23 |
| N:item:40 | item | 牛黄丹 | ごおうたん | Goōtan | Ox Bezoar | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:41 | item | ブルー・ジル | ブルー・ジル | Burū Jiru | Blue Jill | — | — | provisional | et0001 item table | 2026-11-23 |
| N:item:42 | item | 岩長の化粧 | いわながのけしょう | Iwanaganokeshō | Iwanaga's Makeup | — | — |  | et0001 item table | 2026-11-23 |
| N:item:43 | item | 道反玉 | ちがえしのたま | Chigaeshinotama | Revival Bead | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:44 | item | 反魂香 | はんごんこう | Hangonkō | Balm of Life | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:45 | item | ドクキエ～ル | ドクキエ~ル | Dokukie~ru | Poison-B-Gone | — | — | joke brand names (毒消える and so on with a drawn-out ～ル); English joke brands | et0001 item table | 2026-11-23 |
| N:item:46 | item | マヒトレ～ル | マヒトレ~ル | Mahitore~ru | Numb-B-Gone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:47 | item | メガサメ～ル | メガサメ~ル | Megasame~ru | Wake-U-Up | — | — |  | et0001 item table | 2026-11-23 |
| N:item:48 | item | ソクシネ～ル | ソクシネ~ル | Sokushine~ru | Kill-U-Quick | — | — | a dangerous poison | et0001 item table | 2026-11-23 |
| N:item:49 | item | ハイニナ～ル | ハイニナ~ル | Hainina~ru | Get-U-High | — | — |  | et0001 item table | 2026-11-23 |
| N:item:50 | item | 千呪万病撃滅内服薬 | せんじゅまんびょうげきめつないふくやく | Senjumanbyōgekimetsunaifukuyaku | Cure-All Medicine | — | — |  | et0001 item table | 2026-11-23 |
| N:item:51 | item | プチダゴン | プチダゴン | Puchidagon | Petit Dagon | — | — |  | et0001 item table | 2026-11-23 |
| N:item:52 | item | オキシガム | オキシガム | Okishigamu | Oxy Gum | — | — |  | et0001 item table | 2026-11-23 |
| N:item:53 | item | 形代 | かたしろ | Katashiro | Katashiro | — | — | a paper doll that takes on a possessing demon; kept in Japanese | et0001 item table | 2026-11-23 |
| N:item:54 | item | モ～ドクキエ～ル | モ~ドクキエ~ル | Mo~dokukie~ru | Venom-B-Gone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:55 | item | ベルゼブゼリー | ベルゼブゼリー | Beruzebuzerī | Beelze-Jelly | — | — |  | et0001 item table | 2026-11-23 |
| N:item:56 | item | 物夫の香 | もののふのこう | Mononofunokō | Warrior Incense | — | — | raises Strength | et0001 item table | 2026-11-23 |
| N:item:57 | item | 大地の香 | だいちのこう | Daichinokō | Earth Incense | — | — | raises Vitality | et0001 item table | 2026-11-23 |
| N:item:58 | item | 天の香 | てんのこう | Tennokō | Heaven Incense | — | — | raises Intuition | et0001 item table | 2026-11-23 |
| N:item:59 | item | 心魂の香 | しんこんのこう | Shinkonnokō | Spirit Incense | — | — | raises Willpower | et0001 item table | 2026-11-23 |
| N:item:60 | item | 魔性の香 | ましょうのこう | Mashōnokō | Sorcery Incense | — | — | raises Magic | et0001 item table | 2026-11-23 |
| N:item:61 | item | 学人の香 | がくじんのこう | Gakujinnokō | Scholar Incense | — | — | raises Intelligence | et0001 item table | 2026-11-23 |
| N:item:62 | item | 精進の香 | しょうじんのこう | Shōjinnokō | Devotion Incense | — | — | raises Grace | et0001 item table | 2026-11-23 |
| N:item:63 | item | 疾風の香 | はやてのこう | Hayatenokō | Gale Incense | — | — | raises Agility | et0001 item table | 2026-11-23 |
| N:item:64 | item | 職人の香 | しょくにんのこう | Shokuninnokō | Artisan Incense | — | — | raises Dexterity | et0001 item table | 2026-11-23 |
| N:item:65 | item | 貴人の香 | きじんのこう | Kijinnokō | Noble Incense | — | — | raises Charisma | et0001 item table | 2026-11-23 |
| N:item:66 | item | 運の香 | うんのこう | Unnokō | Luck Incense | — | — | raises Luck | et0001 item table | 2026-11-23 |
| N:item:67 | item | フィトストーン | フィトストーン | Fitosutōn | Phytostone | — | — | provisional | et0001 item table | 2026-11-23 |
| N:item:68 | item | フルムーンライト | フルムーンライト | Furumūnraito | Full Moonlight | — | — |  | et0001 item table | 2026-11-23 |
| N:item:69 | item | イグナイター | イグナイター | Igunaitā | Igniter | — | — |  | et0001 item table | 2026-11-23 |
| N:item:70 | item | 手榴弾 | しゅりゅうだん | Shuryūdan | Hand Grenade | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:71 | item | Ｍ４７ドラゴンＡＴＭ | M47ドラゴンATM | M47doragonATM | M47 Dragon ATM | — | — |  | et0001 item table | 2026-11-23 |
| N:item:72 | item | DBW7ゲイボルグ | DBW7ゲイボルグ | DBW7geiborugu | DBW7 Gae Bolg | — | — | DBW: weapons developed by the resistance. Atlus spelling of ゲイボルグ | et0001 item table | 2026-11-23 |
| N:item:73 | item | DBW7ゲイボルグ | DBW7ゲイボルグ | DBW7geiborugu | DBW7 Gae Bolg | — | — |  | et0001 item table | 2026-11-23 |
| N:item:74 | item | 注連縄 | しめなわ | Shimenawa | Shimenawa | — | — | kept in Japanese | et0001 item table | 2026-11-23 |
| N:item:75 | item | 聖水 | せいすい | Seisui | Holy Water | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:76 | item | 金剛鈴 | こんごうれい | Kongōrei | Vajra Bell | — | — |  | et0001 item table | 2026-11-23 |
| N:item:77 | item | 施餓鬼米 | せがきまい | Segakimai | Segaki Rice | — | — |  | et0001 item table | 2026-11-23 |
| N:item:78 | item | 餓鬼玉 | がきだま | Gakidama | Preta Orb | — | — | Preta is Atlus for ガキ | et0001 item table | 2026-11-23 |
| N:item:79 | item | 蠱毒皿 | こどくざら | Kodokuzara | Kodoku Plate | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:80 | item | 雷おこし | かみなりおこし | Kaminariokoshi | Thunder Okoshi | — | — | the Asakusa sweet kaminari-okoshi | et0001 item table | 2026-11-23 |
| N:item:81 | item | 破魔札 | はまふだ | Hamafuda | Expel Charm | — | — | 破魔 is Expel in Atlus terms | et0001 item table | 2026-11-23 |
| N:item:82 | item | 禁縛符 | きんばくふ | Kinbakufu | Binding Charm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:83 | item | マハアギストーン | マハアギストーン | Mahaagisutōn | Maragi Stone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:84 | item | マハザンストーン | マハザンストーン | Mahazansutōn | Mazan Stone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:85 | item | マハブフストーン | マハブフストーン | Mahabufusutōn | Mabufu Stone | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:86 | item | マハジオストーン | マハジオストーン | Mahajiosutōn | Mazio Stone | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:87 | item | アギダイオンストーン | アギダイオンストーン | Agidaionsutōn | Agidyon Stone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:88 | item | ザンダイオンストーン | ザンダイオンストーン | Zandaionsutōn | Zandyon Stone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:89 | item | ブフダイオンストーン | ブフダイオンストーン | Bufudaionsutōn | Bufudyon Stone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:90 | item | ジオンダインストーン | ジオンダインストーン | Jiondainsutōn | Ziondyne Stone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:91 | item | 悪魔じゃらし | あくまじゃらし | Akumajarashi | Demon Teaser | — | — |  | et0001 item table | 2026-11-23 |
| N:item:92 | item | 雷神符 | らいじんふ | Raijinfu | Thunder God Charm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:93 | item | ざくろの土鈴 | ざくろのどれい | Zakuronodorei | Pomegranate Bell | — | — | a clay bell, a charm of Kishimojin | et0001 item table | 2026-11-23 |
| N:item:94 | item | 榊 | さかき | Sakaki | Sakaki | — | — | the sacred Shinto tree; kept in Japanese | et0001 item table | 2026-11-23 |
| N:item:95 | item | コーンフォーン | コーンフォーン | Kōnfōn | Faun Horn | — | — | provisional. コーンフォーン, a horn that confuses. コーン is not ホーン (horn), so the name may be something else (cornophone, a brass instrument, is one candidate) | et0001 item table | 2026-11-23 |
| N:item:96 | item | ＧＮＤ炸裂弾 | ＧＮＤさくれつだん | ＧＮＤsakuretsudan | GND Frag | — | — | GND: grenade rounds | et0001 item table | 2026-11-23 |
| N:item:97 | item | ＧＮＤ焼夷弾 | ＧＮＤしょういだん | ＧＮＤshōidan | GND Incendiary | — | — |  | et0001 item table | 2026-11-23 |
| N:item:98 | item | ＧＮＤ凍結弾 | ＧＮＤとうけつだん | ＧＮＤtōketsudan | GND Freeze | — | — |  | et0001 item table | 2026-11-23 |
| N:item:99 | item | ＧＮＤ煙幕弾 | ＧＮＤえんまくだん | ＧＮＤenmakudan | GND Smoke | — | — |  | et0001 item table | 2026-11-23 |
| N:item:100 | item | ＧＮＤ催眠ガス弾 | ＧＮＤさいみんガスだん | ＧＮＤsaimingasudan | GND Sleep Gas | — | — |  | et0001 item table | 2026-11-23 |
| N:item:101 | item | ＧＮＤ毒ガス弾 | ＧＮＤどくガスだん | ＧＮＤdokugasudan | GND Poison Gas | — | — |  | et0001 item table | 2026-11-23 |
| N:item:102 | item | ＧＮＤ聖水弾 | ＧＮＤせいすいだん | ＧＮＤseisuidan | GND Holy Water | — | — |  | et0001 item table | 2026-11-23 |
| N:item:103 | item | ＧＮＤ封術弾 | ＧＮＤふうじゅつだん | ＧＮＤfūjutsudan | GND Seal | — | — |  | et0001 item table | 2026-11-23 |
| N:item:104 | item | ＧＮＤ破魔弾 | ＧＮＤはまだん | ＧＮＤhamadan | GND Expel | — | — |  | et0001 item table | 2026-11-23 |
| N:item:105 | item | ＧＮＤ呪殺弾 | ＧＮＤじゅさつだん | ＧＮＤjusatsudan | GND Death | — | — |  | et0001 item table | 2026-11-23 |
| N:item:106 | item | マジックＤＪ | マジックDJ | MajikkuDJ | Magic DJ | — | — |  | et0001 item table | 2026-11-23 |
| N:item:107 | item | 分け身の呪符 | わけみのじゅふ | Wakeminojufu | Decoy Charm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:108 | item | 式符 | しきふ | Shikifu | Shikigami Charm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:109 | item | 匂い玉 | においだま | Nioidama | Scent Ball | — | — |  | et0001 item table | 2026-11-23 |
| N:item:110 | item | マジカルインセンス | マジカルインセンス | Majikaruinsensu | Magical Incense | — | — |  | et0001 item table | 2026-11-23 |
| N:item:111 | item | スピードインセンス | スピードインセンス | Supīdoinsensu | Speed Incense | — | — |  | et0001 item table | 2026-11-23 |
| N:item:112 | item | ダミー３ | ダミー3 | Damī3 | Dummy 3 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:113 | item | コアシールド | コアシールド | Koashīrudo | Core Shield | — | — |  | et0001 item table | 2026-11-23 |
| N:item:114 | item | ガーディアンセット | ガーディアンセット | Gādiansetto | Guardian Set | — | — |  | et0001 item table | 2026-11-23 |
| N:item:115 | item | くまのヌイグルミ | くまのヌイグルミ | Kumanonuigurumi | Teddy Bear | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:116 | item | ダミー１ | ダミー1 | Damī1 | Dummy 1 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:117 | item | ダミー４ | ダミー4 | Damī4 | Dummy 4 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:118 | item | 時だましの香 | ときだましのこう | Tokidamashinokō | Timeless Incense | — | — |  | et0001 item table | 2026-11-23 |
| N:item:119 | item | 金塊？ | きんかい？ | Kinkai？ | Gold Bar? | — | — |  | et0001 item table | 2026-11-23 |
| N:item:120 | item | 金塊？ | きんかい？ | Kinkai？ | Gold Bar? | — | — |  | et0001 item table | 2026-11-23 |
| N:item:121 | item | ダミー２ | ダミー2 | Damī2 | Dummy 2 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:122 | item | ネクロノミコン | ネクロノミコン | Nekuronomikon | Necronomicon | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:123 | item | ＤＤＳＶｅｒ１．０ | DDSVer1.0 | DDSVer1.0 | DDS Ver1.0 | — | — | Digital Devil Summoner | et0001 item table | 2026-11-23 |
| N:item:124 | item | ＤＣＳＶｅｒ１．０ | DCSVer1.0 | DCSVer1.0 | DCS Ver1.0 | — | — | Devil Communication System | et0001 item table | 2026-11-23 |
| N:item:125 | item | ＤＣＳマブダチくん | DCSマブダチくん | DCSmabudachikun | DCS Buddy-kun | — | — | マブダチくん: "best pal", with -kun kept | et0001 item table | 2026-11-23 |
| N:item:126 | item | ＡＮＳＶｅｒ１．０ | ANSVer1.0 | ANSVer1.0 | ANS Ver1.0 | — | — | Auto Navigation System | et0001 item table | 2026-11-23 |
| N:item:127 | item | ＡＮＳＶｅｒ２．０ | ANSVer2.0 | ANSVer2.0 | ANS Ver2.0 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:128 | item | ＡＮＳＶｅｒ２．１ | ANSVer2.1 | ANSVer2.1 | ANS Ver2.1 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:129 | item | ＡＭＳＶｅｒ１．０ | AMSVer1.0 | AMSVer1.0 | AMS Ver1.0 | — | — | Auto Mapping System | et0001 item table | 2026-11-23 |
| N:item:130 | item | ＤＡＳＶｅｒ１．１ | DASVer1.1 | DASVer1.1 | DAS Ver1.1 | — | — | Devil Analyze System | et0001 item table | 2026-11-23 |
| N:item:131 | item | ＡＲＳＶｅｒ１．０ | ARSVer1.0 | ARSVer1.0 | ARS Ver1.0 | — | — | Auto Recover System | et0001 item table | 2026-11-23 |
| N:item:132 | item | ＤＡＳＶｅｒ１．０ | DASVer1.0 | DASVer1.0 | DAS Ver1.0 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:133 | item | ＤＡＳＶｅｒ２．０ | DASVer2.0 | DASVer2.0 | DAS Ver2.0 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:134 | item | セーバーⅠ | セーバーI | SēbāI | Saver I | — | — |  | et0001 item table | 2026-11-23 |
| N:item:135 | item | セーバーⅡ | セーバーII | SēbāII | Saver II | — | — |  | et0001 item table | 2026-11-23 |
| N:item:136 | item | セーバーⅢ | セーバーIII | SēbāIII | Saver III | — | — |  | et0001 item table | 2026-11-23 |
| N:item:137 | item | セーバーⅣ | セーバーIV | SēbāIV | Saver IV | — | — |  | et0001 item table | 2026-11-23 |
| N:item:138 | item | セーバーⅤ | セーバーV | SēbāV | Saver V | — | — |  | et0001 item table | 2026-11-23 |
| N:item:139 | item | ＤＥバーニンガー | DEバーニンガー | DEbāningā | DE Burninger | — | — |  | et0001 item table | 2026-11-23 |
| N:item:140 | item | ＤＥエレキンガー | DEエレキンガー | DEerekingā | DE Elekinger | — | — |  | et0001 item table | 2026-11-23 |
| N:item:141 | item | ＤＤマイティクイット | DDマイティクイット | DDmaitikuitto | DD Mighty Quit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:142 | item | ＤＥフローズナー | DEフローズナー | DEfurōzunā | DE Frozener | — | — |  | et0001 item table | 2026-11-23 |
| N:item:143 | item | ＤＭホリーライツ | DMホリーライツ | DMhorīraitsu | DM Holy Lights | — | — |  | et0001 item table | 2026-11-23 |
| N:item:144 | item | ＤＭダークサイダー | DMダークサイダー | DMdākusaidā | DM Darksider | — | — |  | et0001 item table | 2026-11-23 |
| N:item:145 | item | ＤＭデビルマスター | DMデビルマスター | DMdebirumasutā | DM Devil Master | — | — |  | et0001 item table | 2026-11-23 |
| N:item:146 | item | ＢＧＭディスク＃３ | BGMディスク#3 | BGMdisuku#3 | BGM Disc #3 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:147 | item | ＢＧＭディスク＃４ | BGMディスク#4 | BGMdisuku#4 | BGM Disc #4 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:148 | item | ＢＧＭディスク＃５ | BGMディスク#5 | BGMdisuku#5 | BGM Disc #5 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:149 | item | ＤＤイレーサー | DDイレーサー | DDirēsā | DD Eraser | — | — | Digital Devil Eraser; the Akihabara product news on ADAM-23 writes デビルイレーサー: Devil Eraser (ms006a) | et0001 item table | 2026-11-23 |
| N:item:150 | item | ＢＧＭディスク＃１ | BGMディスク#1 | BGMdisuku#1 | BGM Disc #1 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:151 | item | キーカード１ | キーカード1 | Kīkādo1 | Keycard 1 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:152 | item | キーカード２ | キーカード2 | Kīkādo2 | Keycard 2 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:153 | item | キーカード３ | キーカード3 | Kīkādo3 | Keycard 3 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:154 | item | キーカード４ | キーカード4 | Kīkādo4 | Keycard 4 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:155 | item | キーカード５ | キーカード5 | Kīkādo5 | Keycard 5 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:156 | item | キーカード６ | キーカード6 | Kīkādo6 | Keycard 6 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:157 | item | オニキス | オニキス | Onikisu | Onyx | — | — |  | et0001 item table | 2026-11-23 |
| N:item:158 | item | クリスタル | クリスタル | Kurisutaru | Crystal | — | — |  | et0001 item table | 2026-11-23 |
| N:item:159 | item | アクアマリン | アクアマリン | Akuamarin | Aquamarine | — | — |  | et0001 item table | 2026-11-23 |
| N:item:160 | item | ムーンストーン | ムーンストーン | Mūnsutōn | Moonstone | — | — |  | et0001 item table | 2026-11-23 |
| N:item:161 | item | アメジスト | アメジスト | Amejisuto | Amethyst | — | — |  | et0001 item table | 2026-11-23 |
| N:item:162 | item | ターコイズ | ターコイズ | Tākoizu | Turquoise | — | — |  | et0001 item table | 2026-11-23 |
| N:item:163 | item | ローズクォーツ | ローズクォーツ | Rōzukwōtsu | Rose Quartz | — | — |  | et0001 item table | 2026-11-23 |
| N:item:164 | item | ラピスラズリ | ラピスラズリ | Rapisurazuri | Lapis Lazuli | — | — |  | et0001 item table | 2026-11-23 |
| N:item:165 | item | ガーネット | ガーネット | Gānetto | Garnet | — | — |  | et0001 item table | 2026-11-23 |
| N:item:166 | item | オパール | オパール | Opāru | Opal | — | — |  | et0001 item table | 2026-11-23 |
| N:item:167 | item | トパーズ | トパーズ | Topāzu | Topaz | — | — |  | et0001 item table | 2026-11-23 |
| N:item:168 | item | パール | パール | Pāru | Pearl | — | — |  | et0001 item table | 2026-11-23 |
| N:item:169 | item | ルビー | ルビー | Rubī | Ruby | — | — |  | et0001 item table | 2026-11-23 |
| N:item:170 | item | サファイア | サファイア | Safaia | Sapphire | — | — |  | et0001 item table | 2026-11-23 |
| N:item:171 | item | エメラルド | エメラルド | Emerarudo | Emerald | — | — |  | et0001 item table | 2026-11-23 |
| N:item:172 | item | ダイアモンド | ダイアモンド | Daiamondo | Diamond | — | — |  | et0001 item table | 2026-11-23 |
| N:item:173 | item | 恋人の右脚 | こいびとのみぎあし | Koibitonomigiashi | Lover's Right Leg | — | — |  | et0001 item table | 2026-11-23 |
| N:item:174 | item | 恋人の左脚 | こいびとのひだりあし | Koibitonohidariashi | Lover's Left Leg | — | — |  | et0001 item table | 2026-11-23 |
| N:item:175 | item | 恋人の右腕 | こいびとのみぎうで | Koibitonomigiude | Lover's Right Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:176 | item | 恋人の左腕 | こいびとのひだりうで | Koibitonohidariude | Lover's Left Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:177 | item | 恋人の胸部 | こいびとのきょうぶ | Koibitonokyōbu | Lover's Chest | — | — |  | et0001 item table | 2026-11-23 |
| N:item:178 | item | 恋人の腹部 | こいびとのふくぶ | Koibitonofukubu | Lover's Abdomen | — | — |  | et0001 item table | 2026-11-23 |
| N:item:179 | item | 恋人の頭部 | こいびとのとうぶ | Koibitonotōbu | Lover's Head | — | — |  | et0001 item table | 2026-11-23 |
| N:item:180 | item | 恋人の心臓 | こいびとのしんぞう | Koibitonoshinzō | Lover's Heart | — | — |  | et0001 item table | 2026-11-23 |
| N:item:181 | item | サイバーレッグＲ | サイバーレッグR | SaibāregguR | Cyber Leg R | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:182 | item | サイバーレッグＬ | サイバーレッグL | SaibāregguL | Cyber Leg L | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:183 | item | サイバーアームＲ | サイバーアームR | SaibāāmuR | Cyber Arm R | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:184 | item | サイバーアームＬ | サイバーアームL | SaibāāmuL | Cyber Arm L | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:185 | item | ニュートンの残骸 | ニュートンのざんがい | Nyūtonnozangai | Newton's Remains | — | — |  | et0001 item table | 2026-11-23 |
| N:item:186 | item | 個人用培養槽 | こじんようばいようそう | Kojin'yōbaiyōsō | Personal Bio-Tank | — | — |  | et0001 item table | 2026-11-23 |
| N:item:187 | item | 加護目の紋章 | かごめのもんしょう | Kagomenomonshō | Kagome Crest | — | — | a hexagram crest; 籠目 written with 加護 (divine protection) | et0001 item table | 2026-11-23 |
| N:item:188 | item | 恋人のペンダント | こいびとのペンダント | Koibitonopendanto | Lover's Pendant | — | — |  | et0001 item table | 2026-11-23 |
| N:item:189 | item | シナリオダミー２ | シナリオダミー2 | Shinariodamī2 | Scenario Dummy 2 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:190 | item | ラビスシジル | ラビスシジル | Rabisushijiru | Lapis Sigil | — | — | provisional. ラビスシジル, the sigil that seals Marduk; the description says it is cut in stone (lapis). As written (ビ, not ピ) it could also be Rabisu, an Akkadian demon | et0001 item table | 2026-11-23 |
| N:item:191 | item | 銘刀肥後守 | めいとう ひごのかみ | Meitō Higonokami | Higonokami | — | — | a real brand of pocket knife, billed here as a famed blade | et0001 item table | 2026-11-23 |
| N:item:192 | item | 鉄パイプ | てつパイプ | Tetsupaipu | Iron Pipe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:193 | item | ねじくれた塊 | ねじくれたかたまり | Nejikuretakatamari | Twisted Lump | — | — |  | et0001 item table | 2026-11-23 |
| N:item:194 | item | スパイクロッド | スパイクロッド | Supaikuroddo | Spiked Rod | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:195 | item | 妖刀竹光 | ようとう たけみつ | Yōtō Takemitsu | Cursed Takemitsu | — | — | a "cursed blade" that is a bamboo practice sword | et0001 item table | 2026-11-23 |
| N:item:196 | item | 錆ついた剣 | さびついたけん | Sabitsuitaken | Rusty Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:197 | item | 腐れた爪 | くされたつめ | Kusaretatsume | Rotten Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:198 | item | 樫の棍棒 | かしのこんぼう | Kashinokonbō | Oak Club | — | — |  | et0001 item table | 2026-11-23 |
| N:item:199 | item | サバイバルナイフ | サバイバルナイフ | Sabaibarunaifu | Survival Knife | — | — |  | et0001 item table | 2026-11-23 |
| N:item:200 | item | 鉛の鉤爪 | なまりのかぎづめ | Namarinokagizume | Lead Claws | — | — |  | et0001 item table | 2026-11-23 |
| N:item:201 | item | トンファー | トンファー | Tonfā | Tonfa | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:202 | item | コンバットナイフ | コンバットナイフ | Konbattonaifu | Combat Knife | — | — |  | et0001 item table | 2026-11-23 |
| N:item:203 | item | ビリビリレンチ | ビリビリレンチ | Biribirirenchi | Zap Wrench | — | — |  | et0001 item table | 2026-11-23 |
| N:item:204 | item | ニードルレイピア | ニードルレイピア | Nīdorureipia | Needle Rapier | — | — |  | et0001 item table | 2026-11-23 |
| N:item:205 | item | ハウンドブレイド | ハウンドブレイド | Haundobureido | Hound Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:206 | item | ブッチャーブレイド | ブッチャーブレイド | Butchābureido | Butcher Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:207 | item | ジャックナイフ | ジャックナイフ | Jakkunaifu | Jackknife | — | — |  | et0001 item table | 2026-11-23 |
| N:item:208 | item | スタンロッド | スタンロッド | Sutanroddo | Stun Rod | — | — |  | et0001 item table | 2026-11-23 |
| N:item:209 | item | なまくら | なまくら | Namakura | Dull Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:210 | item | ブロンズソード | ブロンズソード | Buronzusōdo | Bronze Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:211 | item | 魔獣の爪 | まじゅうのつめ | Majūnotsume | Beast Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:212 | item | ロータスワンド | ロータスワンド | Rōtasuwando | Lotus Wand | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:213 | item | 血を流す剣 | ちをながすけん | Chionagasuken | Bleeding Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:214 | item | フリッパー | フリッパー | Furippā | Flipper | — | — |  | et0001 item table | 2026-11-23 |
| N:item:215 | item | 不知ずの棘 | しらずのとげ | Shirazunotoge | Unknown Thorn | — | — |  | et0001 item table | 2026-11-23 |
| N:item:216 | item | いけない注射 | いけないちゅうしゃ | Ikenaichūsha | Naughty Syringe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:217 | item | ロングソード | ロングソード | Rongusōdo | Long Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:218 | item | スパイラルホーン | スパイラルホーン | Supairaruhōn | Spiral Horn | — | — |  | et0001 item table | 2026-11-23 |
| N:item:219 | item | バグナク | バグナク | Bagunaku | Bagh Nakh | — | — |  | et0001 item table | 2026-11-23 |
| N:item:220 | item | 苦無 | くない | Kunai | Kunai | — | — |  | et0001 item table | 2026-11-23 |
| N:item:221 | item | サーベル | サーベル | Sāberu | Saber | — | — |  | et0001 item table | 2026-11-23 |
| N:item:222 | item | あぶない注射 | あぶないちゅうしゃ | Abunaichūsha | Dangerous Syringe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:223 | item | メイス | メイス | Meisu | Mace | — | — |  | et0001 item table | 2026-11-23 |
| N:item:224 | item | アセイミーナイフ | アセイミーナイフ | Aseimīnaifu | Athame | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:225 | item | エルボーブレイド | エルボーブレイド | Erubōbureido | Elbow Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:226 | item | バトルハンマー | バトルハンマー | Batoruhanmā | Warhammer | — | — | Atlus for バトルハンマー | et0001 item table | 2026-11-23 |
| N:item:227 | item | タルワール | タルワール | Taruwāru | Talwar | — | — |  | et0001 item table | 2026-11-23 |
| N:item:228 | item | オーラカッター | オーラカッター | Ōrakattā | Aura Cutter | — | — |  | et0001 item table | 2026-11-23 |
| N:item:229 | item | グラディウス | グラディウス | Guradiusu | Gladius | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:230 | item | 妖精の鎚 | ようせいのつち | Yōseinotsuchi | Fairy Hammer | — | — |  | et0001 item table | 2026-11-23 |
| N:item:231 | item | アマゾンニードル | アマゾンニードル | Amazonnīdoru | Amazon Needle | — | — |  | et0001 item table | 2026-11-23 |
| N:item:232 | item | バトルチェーンソー | バトルチェーンソー | Batoruchēnsō | Battle Chainsaw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:233 | item | バトルスピアー | バトルスピアー | Batorusupiā | Battle Spear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:234 | item | 鋭い爪 | するどいつめ | Surudoitsume | Sharp Claws | — | — |  | et0001 item table | 2026-11-23 |
| N:item:235 | item | セラミックブレード | セラミックブレード | Seramikkuburēdo | Ceramic Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:236 | item | ポイズンブレイド | ポイズンブレイド | Poizunbureido | Poison Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:237 | item | 仕置きの長針 | しおきのながばり | Shiokinonagabari | Punishing Needle | — | — |  | et0001 item table | 2026-11-23 |
| N:item:238 | item | 薙刀 | なぎなた | Naginata | Naginata | — | — |  | et0001 item table | 2026-11-23 |
| N:item:239 | item | 鋼鉄の牙 | こうてつのきば | Kōtetsunokiba | Steel Fangs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:240 | item | クィーンビュート | クィーンビュート | Kwīnbyūto | Queen's Whip | — | — | translated by meaning: the description calls it a leather battle whip for women; ビュート is not an English word | et0001 item table | 2026-11-23 |
| N:item:241 | item | モーニングムーン | モーニングムーン | Mōningumūn | Morning Moon | — | — |  | et0001 item table | 2026-11-23 |
| N:item:242 | item | エーテルブレード | エーテルブレード | Ēteruburēdo | Ether Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:243 | item | カタナ | カタナ | Katana | Katana | — | — |  | et0001 item table | 2026-11-23 |
| N:item:244 | item | ヘルズカッター | ヘルズカッター | Heruzukattā | Hell's Cutter | — | — |  | et0001 item table | 2026-11-23 |
| N:item:245 | item | クリス | クリス | Kurisu | Kris | — | — |  | et0001 item table | 2026-11-23 |
| N:item:246 | item | バトルアクス | バトルアクス | Batoruakusu | Battle Axe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:247 | item | 拷問の鞭 | ごうもんのむち | Gōmonnomuchi | Torture Whip | — | — |  | et0001 item table | 2026-11-23 |
| N:item:248 | item | 呪いの爪 | のろいのつめ | Noroinotsume | Cursed Claws | — | — |  | et0001 item table | 2026-11-23 |
| N:item:249 | item | フレイムロッド | フレイムロッド | Fureimuroddo | Flame Rod | — | — |  | et0001 item table | 2026-11-23 |
| N:item:250 | item | 忍者刀 | にんじゃとう | Ninjatō | Ninja Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:251 | item | 悪鬼の牙 | あっきのきば | Akkinokiba | Demon Fangs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:252 | item | 秘孔針 | ひこうしん | Hikōshin | Curse Needle | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:253 | item | デッドハンド | デッドハンド | Deddohando | Dead Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:254 | item | 八卦鉞 | はっけえつ | Hakkētsu | Trigram Axe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:255 | item | ソウルバッシャー | ソウルバッシャー | Sourubasshā | Soul Basher | — | — |  | et0001 item table | 2026-11-23 |
| N:item:256 | item | ツェペシュ | ツェペシュ | Tsepeshu | Tepes | — | — |  | et0001 item table | 2026-11-23 |
| N:item:257 | item | テクノカッター | テクノカッター | Tekunokattā | Techno Cutter | — | — |  | et0001 item table | 2026-11-23 |
| N:item:258 | item | オーラリーパー | オーラリーパー | Ōrarīpā | Aura Reaper | — | — |  | et0001 item table | 2026-11-23 |
| N:item:259 | item | 炎の剣 | ほのおのけん | Honōnoken | Fire Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:260 | item | 天叢雲剣レプリカ | あめのむらくものつるぎレプリカ | Amenomurakumonotsurugirepurika | Murakumo Replica | — | — |  | et0001 item table | 2026-11-23 |
| N:item:261 | item | アストラルカッター | アストラルカッター | Asutorarukattā | Astral Cutter | — | — |  | et0001 item table | 2026-11-23 |
| N:item:262 | item | 水の剣 | みずのけん | Mizunoken | Water Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:263 | item | ブレードアーム | ブレードアーム | Burēdoāmu | Blade Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:264 | item | スパイダークロウ | スパイダークロウ | Supaidākurou | Spider Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:265 | item | 超棍棒 | ちょうこんぼう | Chōkonbō | Super Club | — | — |  | et0001 item table | 2026-11-23 |
| N:item:266 | item | 大丈夫の槍 | ますらおのやり | Masuraonoyari | Stalwart's Spear | — | — | provisional. Reading unverified | et0001 item table | 2026-11-23 |
| N:item:267 | item | しびれる剣 | しびれるけん | Shibireruken | Numbing Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:268 | item | 鋼鉄の鉤爪 | こうてつのかぎづめ | Kōtetsunokagizume | Steel Claws | — | — |  | et0001 item table | 2026-11-23 |
| N:item:269 | item | デヴィルクロウ | デヴィルクロウ | Devirukurou | Devil Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:270 | item | ヒートウィップ | ヒートウィップ | Hītowippu | Heat Whip | — | — |  | et0001 item table | 2026-11-23 |
| N:item:271 | item | トライホーン | トライホーン | Toraihōn | Tri-Horn | — | — |  | et0001 item table | 2026-11-23 |
| N:item:272 | item | ヒートカッター | ヒートカッター | Hītokattā | Heat Cutter | — | — |  | et0001 item table | 2026-11-23 |
| N:item:273 | item | 舐める鞭 | なめるむち | Namerumuchi | Licking Whip | — | — |  | et0001 item table | 2026-11-23 |
| N:item:274 | item | 召魔杖 | しょうまじょう | Shōmajō | Summoner's Staff | — | — |  | et0001 item table | 2026-11-23 |
| N:item:275 | item | 深紅の長巻 | しんくのながまき | Shinkunonagamaki | Crimson Nagamaki | — | — |  | et0001 item table | 2026-11-23 |
| N:item:276 | item | オーラバスター | オーラバスター | Ōrabasutā | Aura Buster | — | — |  | et0001 item table | 2026-11-23 |
| N:item:277 | item | イケイケ注射 | イケイケちゅうしゃ | Ikeikechūsha | Go-Go Syringe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:278 | item | 飛び丸 | とびまる | Tobimaru | Tobimaru | — | — |  | et0001 item table | 2026-11-23 |
| N:item:279 | item | ホーンオブヒーリング | ホーンオブヒーリング | Hōn'obuhīringu | Horn of Healing | — | — |  | et0001 item table | 2026-11-23 |
| N:item:280 | item | 知られざる手 | しられざるて | Shirarezarute | Unknown Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:281 | item | スコルピオテール | スコルピオテール | Sukorupiotēru | Scorpio Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:282 | item | 断頭剣 | だんとうけん | Dantōken | Beheading Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:283 | item | 十字剣 | じゅうじけん | Jūjiken | Cross Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:284 | item | フロストロッド | フロストロッド | Furosutoroddo | Frost Rod | — | — |  | et0001 item table | 2026-11-23 |
| N:item:285 | item | ジャイアントタスク | ジャイアントタスク | Jaiantotasuku | Giant Tusk | — | — |  | et0001 item table | 2026-11-23 |
| N:item:286 | item | 陰火の剣 | いんかのけん | Inkanoken | Ghostfire Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:287 | item | ロケットハンマー | ロケットハンマー | Rokettohanmā | Rocket Hammer | — | — |  | et0001 item table | 2026-11-23 |
| N:item:288 | item | 鬼哭槍 | きこくそう | Kikokusō | Demon-Wail Spear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:289 | item | 必殺鬼殺し | ひっさつ おにごろし | Hissatsu Onigoroshi | Deadly Onigoroshi | — | — |  | et0001 item table | 2026-11-23 |
| N:item:290 | item | DBW1ハルパーソード | DBW1ハルパーソード | DBW1harupāsōdo | DBW1 Harpe Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:291 | item | ゴールドホーン | ゴールドホーン | Gōrudohōn | Gold Horn | — | — |  | et0001 item table | 2026-11-23 |
| N:item:292 | item | 銘刀虎徹 | めいとう こてつ | Meitō Kotetsu | Kotetsu | — | — |  | et0001 item table | 2026-11-23 |
| N:item:293 | item | ナイトブレード | ナイトブレード | Naitoburēdo | Night Blade | — | — | provisional. ナイト could be night or knight | et0001 item table | 2026-11-23 |
| N:item:294 | item | サイバーブレード | サイバーブレード | Saibāburēdo | Cyber Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:295 | item | 虹色の杖 | にじいろのつえ | Nijiironotsue | Rainbow Staff | — | — |  | et0001 item table | 2026-11-23 |
| N:item:296 | item | ダインスレイフ | ダインスレイフ | Dainsureifu | Dainsleif | — | — |  | et0001 item table | 2026-11-23 |
| N:item:297 | item | 酔夢剣 | すいむけん | Suimuken | Drunken Dream | — | — |  | et0001 item table | 2026-11-23 |
| N:item:298 | item | 烏刃丸 | うばまる | Ubamaru | Crowblade | — | — | provisional. Reading unverified | et0001 item table | 2026-11-23 |
| N:item:299 | item | ライトニングウィップ | ライトニングウィップ | Raitoninguwippu | Lightning Whip | — | — |  | et0001 item table | 2026-11-23 |
| N:item:300 | item | 聖王の槍 | せいおうのやり | Seiōnoyari | Holy King's Spear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:301 | item | DBW6アンサラー | DBW6アンサラー | DBW6ansarā | DBW6 Answerer | — | — | the sword Fragarach, "the Answerer" | et0001 item table | 2026-11-23 |
| N:item:302 | item | 七星剣 | しちせいけん | Shichiseiken | Seven-Star Sword | — | — | Atlus has "7-Star Sword" in SMT I, cut for space | et0001 item table | 2026-11-23 |
| N:item:303 | item | ヘルムクラッシャー | ヘルムクラッシャー | Herumukurasshā | Helm Crusher | — | — |  | et0001 item table | 2026-11-23 |
| N:item:304 | item | 椿散らし | つばきちらし | Tsubakichirashi | Falling Camellia | — | — |  | et0001 item table | 2026-11-23 |
| N:item:305 | item | ナックルブラスター | ナックルブラスター | Nakkuruburasutā | Knuckle Blaster | — | — |  | et0001 item table | 2026-11-23 |
| N:item:306 | item | 死者の杖 | ししゃのつえ | Shishanotsue | Staff of the Dead | — | — |  | et0001 item table | 2026-11-23 |
| N:item:307 | item | ブレードワイヤー | ブレードワイヤー | Burēdowaiyā | Blade Wire | — | — |  | et0001 item table | 2026-11-23 |
| N:item:308 | item | オクトパイク | オクトパイク | Okutopaiku | Octo Pike | — | — |  | et0001 item table | 2026-11-23 |
| N:item:309 | item | DBW4ミョルニル | DBW4ミョルニル | DBW4myoruniru | DBW4 Mjolnir | — | — |  | et0001 item table | 2026-11-23 |
| N:item:310 | item | くちなわの剣 | くちなわのけん | Kuchinawanoken | Kuchinawa Sword | — | — | Atlus has "Kuchinawa" | et0001 item table | 2026-11-23 |
| N:item:311 | item | 龍王の爪 | りゅうおうのつめ | Ryūōnotsume | Dragon King's Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:312 | item | 風塵剣 | ふうじんけん | Fūjinken | Dustwind Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:313 | item | デスブレイド | デスブレイド | Desubureido | Death Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:314 | item | ダイアモンドファング | ダイアモンドファング | Daiamondofangu | Diamond Fang | — | — |  | et0001 item table | 2026-11-23 |
| N:item:315 | item | 氷狼剣 | ひょうろうけん | Hyōrōken | Ice Wolf Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:316 | item | 雷迅剣 | らいじんけん | Raijinken | Thunderbolt Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:317 | item | メガトンアックス | メガトンアックス | Megaton'akkusu | Megaton Axe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:318 | item | DBW5グングニル | DBW5グングニル | DBW5gunguniru | DBW5 Gungnir | — | — |  | et0001 item table | 2026-11-23 |
| N:item:319 | item | 草薙剣 | くさなぎのつるぎ | Kusanaginotsurugi | Kusanagi Sword | — | — | one of the three regalia | et0001 item table | 2026-11-23 |
| N:item:320 | item | 青水晶の杖 | あおすいしょうのつえ | Aosuishōnotsue | Blue Crystal Staff | — | — |  | et0001 item table | 2026-11-23 |
| N:item:321 | item | 火龍剣 | かりゅうけん | Karyūken | Fire Dragon Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:322 | item | 黄金の武器 | おうごんのぶき | Ōgonnobuki | Golden Weapon | — | — |  | et0001 item table | 2026-11-23 |
| N:item:323 | item | 銘刀備前長船 | めいとう びぜんおさふね | Meitō Bizen'osafune | Bizen Osafune | — | — | Atlus has "Osafune" | et0001 item table | 2026-11-23 |
| N:item:324 | item | 妖刀ニヒル | ようとうニヒル | Yōtōnihiru | Nihil Sword | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:325 | item | 金剛杵 | こんごうしょ | Kongōsho | Vajra | — | — |  | et0001 item table | 2026-11-23 |
| N:item:326 | item | 銘刀正宗 | めいとう まさむね | Meitō Masamune | Masamune | — | — |  | et0001 item table | 2026-11-23 |
| N:item:327 | item | 世界蛇の牙 | せかいへびのきば | Sekaihebinokiba | World Serpent Fang | — | — |  | et0001 item table | 2026-11-23 |
| N:item:328 | item | 妖刀村正 | ようとう むらまさ | Yōtō Muramasa | Muramasa | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:329 | item | ヘカトンアックス | ヘカトンアックス | Hekaton'akkusu | Hecaton Axe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:330 | item | 天叢雲剣 | あめのむらくものつるぎ | Amenomurakumonotsurugi | Ame-no-Murakumo | — | — |  | et0001 item table | 2026-11-23 |
| N:item:331 | item | ドゥルジ | ドゥルジ | Duruji | Druj | — | — |  | et0001 item table | 2026-11-23 |
| N:item:332 | item | ストームブリンガー | ストームブリンガー | Sutōmuburingā | Stormbringer | — | — |  | et0001 item table | 2026-11-23 |
| N:item:333 | item | マイトレーヤの剣 | マイトレーヤのけん | Maitorēyanoken | Maitreya's Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:334 | item | グラーム | グラーム | Gurāmu | Gram | — | — |  | et0001 item table | 2026-11-23 |
| N:item:335 | item | 布津御霊剣 | ふつのみたまのつるぎ | Futsunomitamanotsurugi | Futsu-no-Mitama | — | — |  | et0001 item table | 2026-11-23 |
| N:item:336 | item | ゲイボルグ | ゲイボルグ | Geiborugu | Gae Bolg | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:337 | item | 豊穣の剣 | ほうじょうのけん | Hōjōnoken | Sword of Plenty | — | — | 豊穣 set: "of Plenty" | et0001 item table | 2026-11-23 |
| N:item:338 | item | 火之迦具土剣 | ひのかぐつちのつるぎ | Hinokagutsuchinotsurugi | Hinokagutsuchi | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:339 | item | ダグザの棍棒 | ダグザのこんぼう | Daguzanokonbō | Dagda's Club | — | — |  | et0001 item table | 2026-11-23 |
| N:item:340 | item | カーラヴァジュラ | カーラヴァジュラ | Kāravajura | Kala Vajra | — | — |  | et0001 item table | 2026-11-23 |
| N:item:341 | item | ４４マグナム | 44マグナム | 44magunamu | .44 Magnum | — | — |  | et0001 item table | 2026-11-23 |
| N:item:342 | item | デザートイーグル | デザートイーグル | Dezātoīguru | Desert Eagle | — | — |  | et0001 item table | 2026-11-23 |
| N:item:343 | item | DBW3ダビデスリング | DBW3ダビデスリング | DBW3dabidesuringu | DBW3 David's Sling | — | — |  | et0001 item table | 2026-11-23 |
| N:item:344 | item | ８９式自動小銃 | はちきゅうしきじどうしょうじゅう | Hachikyūshikijidōshōjū | Type 89 Rifle | — | — |  | et0001 item table | 2026-11-23 |
| N:item:345 | item | ＦＡＭＡＳ | FAMAS | FAMAS | FAMAS | — | — |  | et0001 item table | 2026-11-23 |
| N:item:346 | item | グランファッカー | グランファッカー | Guranfakkā | Grand Fucker | — | — | provisional. グランファッカー, a joke gun name; severity kept (style guide, profanity). For the owner to confirm | et0001 item table | 2026-11-23 |
| N:item:347 | item | ＸＭ１７７Ｅ２ | XM177E2 | XM177E2 | XM177E2 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:348 | item | Ｍ１６Ａ２ | M16A2 | M16A2 | M16A2 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:349 | item | Ｍ２４９ミニミ | M249ミニミ | M249minimi | M249 Minimi | — | — |  | et0001 item table | 2026-11-23 |
| N:item:350 | item | トカレフＭ５４ | トカレフM54 | TokarefuM54 | Tokarev M54 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:351 | item | ＡＫ４７ | AK47 | AK47 | AK47 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:352 | item | ＡＲ１０ | AR10 | AR10 | AR10 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:353 | item | Ｌ９６Ａ１ | L96A1 | L96A1 | L96A1 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:354 | item | ６４式自動小銃 | ろくよんしきじどうしょうじゅう | Rokuyonshikijidōshōjū | Type 64 Rifle | — | — |  | et0001 item table | 2026-11-23 |
| N:item:355 | item | ＦＮ＿ＦＡＬ | FN_FAL | FN_FAL | FN FAL | — | — |  | et0001 item table | 2026-11-23 |
| N:item:356 | item | ＳＩＧ＿ＳＧ５１０ | SIG_SG510 | SIG_SG510 | SIG SG510 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:357 | item | ミニガン | ミニガン | Minigan | Minigun | — | — |  | et0001 item table | 2026-11-23 |
| N:item:358 | item | ナンブ・スーパー | ナンブ・スーパー | Nanbu Sūpā | Nambu Super | — | — |  | et0001 item table | 2026-11-23 |
| N:item:359 | item | ワルサーＰ１ | ワルサーP1 | WarusāP1 | Walther P1 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:360 | item | ベレッタＭ９２Ｆ | ベレッタM92F | BerettaM92F | Beretta M92F | — | — |  | et0001 item table | 2026-11-23 |
| N:item:361 | item | Ｃｚ７５ | Cz75 | Cz75 | Cz75 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:362 | item | ウージー | ウージー | Ūjī | Uzi | — | — |  | et0001 item table | 2026-11-23 |
| N:item:363 | item | ヨシツネＮ９ | ヨシツネN9 | YoshitsuneN9 | Yoshitsune N9 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:364 | item | イングラムＭ１１ | イングラムM11 | InguramuM11 | Ingram M11 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:365 | item | ＭＰ５ＫＡ５ | MP5KA5 | MP5KA5 | MP5KA5 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:366 | item | ステアーＡＵＧ／Ｃ | ステアーAUG/C | SuteāAUG/C | Steyr AUG/C | — | — |  | et0001 item table | 2026-11-23 |
| N:item:367 | item | フォトンスリング | フォトンスリング | Fotonsuringu | Photon Sling | — | — |  | et0001 item table | 2026-11-23 |
| N:item:368 | item | レーザー種子島 | レーザーたねがしま | Rēzātanegashima | Laser Tanegashima | — | — | tanegashima: the old Japanese matchlock | et0001 item table | 2026-11-23 |
| N:item:369 | item | ヘヴンズファイア | ヘヴンズファイア | Hevunzufaia | Heaven's Fire | — | — |  | et0001 item table | 2026-11-23 |
| N:item:370 | item | DBW8ブリューナク | DBW8ブリューナク | DBW8buryūnaku | DBW8 Brionac | — | — | Atlus spelling of ブリューナク | et0001 item table | 2026-11-23 |
| N:item:371 | item | ハイパーフォトン | ハイパーフォトン | Haipāfoton | Hyper Photon | — | — |  | et0001 item table | 2026-11-23 |
| N:item:372 | item | DBW9レーヴァテイン | DBW9レーヴァテイン | DBW9rēvatein | DBW9 Laevateinn | — | — |  | et0001 item table | 2026-11-23 |
| N:item:373 | item | エクスカリバーＭｋⅣ | エクスカリバーMkIV | EkusukaribāMkIV | Excalibur Mk IV | — | — |  | et0001 item table | 2026-11-23 |
| N:item:374 | item | メギドフレイム | メギドフレイム | Megidofureimu | Megido Flame | — | — |  | et0001 item table | 2026-11-23 |
| N:item:375 | item | モスバーグＭ５００ | モスバーグM500 | MosubāguM500 | Mossberg M500 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:376 | item | レミントンＭ３１ | レミントンM31 | RemintonM31 | Remington M31 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:377 | item | ＳＰＡＳ１２ | SPAS12 | SPAS12 | SPAS12 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:378 | item | デビルバッシャー | デビルバッシャー | Debirubasshā | Devil Basher | — | — |  | et0001 item table | 2026-11-23 |
| N:item:379 | item | 妖精の弓 | ようせいのゆみ | Yōseinoyumi | Fairy Bow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:380 | item | 魔法のトネリコの弓 | まほうのトネリコのゆみ | Mahōnotonerikonoyumi | Magic Ash Bow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:381 | item | ボウガン | ボウガン | Bougan | Crossbow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:382 | item | 小弓 | しょうきゅう | Shōkyū | Short Bow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:383 | item | 剛弓 | ごうきゅう | Gōkyū | War Bow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:384 | item | 神弓 | しんきゅう | Shinkyū | Divine Bow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:385 | item | 天津弓 | あまつゆみ | Amatsuyumi | Amatsu Bow | — | — | 天津 set: "Amatsu", the heavenly gods | et0001 item table | 2026-11-23 |
| N:item:386 | item | 9mm通常弾 | 9mmつうじょうだん | 9mmtsūjōdan | 9mm Standard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:387 | item | 9mm雷撃弾 | 9mmらいげきだん | 9mmraigekidan | 9mm Shock | — | — |  | et0001 item table | 2026-11-23 |
| N:item:388 | item | 9mm神経弾 | 9mmしんけいだん | 9mmshinkeidan | 9mm Nerve | — | — |  | et0001 item table | 2026-11-23 |
| N:item:389 | item | 9mm退魔弾 | 9mmたいまだん | 9mmtaimadan | 9mm Banishing | — | — |  | et0001 item table | 2026-11-23 |
| N:item:390 | item | 9mm強化弾 | 9mmきょうかだん | 9mmkyōkadan | 9mm Enhanced | — | — |  | et0001 item table | 2026-11-23 |
| N:item:391 | item | 9mm徹甲弾 | 9mmてっこうだん | 9mmtekkōdan | 9mm AP | — | — | armor-piercing | et0001 item table | 2026-11-23 |
| N:item:392 | item | 9mm劣化ウラン弾 | 9mmれっかウランだん | 9mmrekkaurandan | 9mm Uranium | — | — | depleted uranium | et0001 item table | 2026-11-23 |
| N:item:393 | item | 9mmアダマント弾 | — | — | 9mm Adamant | — | — |  | et0001 item table | 2026-11-23 |
| N:item:394 | item | 7.62mm通常弾 | 7.62mmつうじょうだん | 7.62mmtsūjōdan | 7.62mm Standard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:395 | item | 7.62mm退魔弾 | 7.62mmたいまだん | 7.62mmtaimadan | 7.62mm Banishing | — | — |  | et0001 item table | 2026-11-23 |
| N:item:396 | item | 7.62mm強化弾 | 7.62mmきょうかだん | 7.62mmkyōkadan | 7.62mm Enhanced | — | — |  | et0001 item table | 2026-11-23 |
| N:item:397 | item | 7.62mm徹甲弾 | 7.62mmてっこうだん | 7.62mmtekkōdan | 7.62mm AP | — | — |  | et0001 item table | 2026-11-23 |
| N:item:398 | item | 7.62mmアダマント弾 | — | — | 7.62mm Adamant | — | — |  | et0001 item table | 2026-11-23 |
| N:item:399 | item | 7.62mm硫化水銀弾 | 7.62mmりゅうかすいぎんだん | 7.62mmryūkasuigindan | 7.62mm Cinnabar | — | — | mercury sulfide, that is cinnabar | et0001 item table | 2026-11-23 |
| N:item:400 | item | 5.56mm通常弾 | 5.56mmつうじょうだん | 5.56mmtsūjōdan | 5.56mm Standard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:401 | item | 5.56mm神経弾 | 5.56mmしんけいだん | 5.56mmshinkeidan | 5.56mm Nerve | — | — |  | et0001 item table | 2026-11-23 |
| N:item:402 | item | 5.56mm退魔弾 | 5.56mmたいまだん | 5.56mmtaimadan | 5.56mm Banishing | — | — |  | et0001 item table | 2026-11-23 |
| N:item:403 | item | 5.56mm強化弾 | 5.56mmきょうかだん | 5.56mmkyōkadan | 5.56mm Enhanced | — | — |  | et0001 item table | 2026-11-23 |
| N:item:404 | item | 5.56mmアダマント弾 | — | — | 5.56mm Adamant | — | — |  | et0001 item table | 2026-11-23 |
| N:item:405 | item | 5.56mm硫化水銀弾 | 5.56mmりゅうかすいぎんだん | 5.56mmryūkasuigindan | 5.56mm Cinnabar | — | — |  | et0001 item table | 2026-11-23 |
| N:item:406 | item | 44MAG通常弾 | 44MAGつうじょうだん | 44MAGtsūjōdan | 44MAG Standard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:407 | item | 44MAG退魔弾 | 44MAGたいまだん | 44MAGtaimadan | 44MAG Banishing | — | — |  | et0001 item table | 2026-11-23 |
| N:item:408 | item | 44MAG徹甲弾 | 44MAGてっこうだん | 44MAGtekkōdan | 44MAG AP | — | — |  | et0001 item table | 2026-11-23 |
| N:item:409 | item | 44MAGアダマント弾 | — | — | 44MAG Adamant | — | — |  | et0001 item table | 2026-11-23 |
| N:item:410 | item | 44MAG硫化水銀弾 | 44MAGりゅうかすいぎんだん | 44MAGryūkasuigindan | 44MAG Cinnabar | — | — |  | et0001 item table | 2026-11-23 |
| N:item:411 | item | ＳＳ通常弾 | ＳＳつうじょうだん | ＳＳtsūjōdan | SS Standard | — | — | SS: shotgun shells | et0001 item table | 2026-11-23 |
| N:item:412 | item | ＳＳ劣化ウラン弾 | ＳＳれっかウランだん | ＳＳrekkaurandan | SS Uranium | — | — |  | et0001 item table | 2026-11-23 |
| N:item:413 | item | ＳＳグラマー弾 | — | — | SS Glamour | — | — | provisional. グラマー弾 | et0001 item table | 2026-11-23 |
| N:item:414 | item | ＳＳ圧搾弾 | ＳＳあっさくだん | ＳＳassakudan | SS Compression | — | — |  | et0001 item table | 2026-11-23 |
| N:item:415 | item | ＳＳ光子弾 | ＳＳこうしだん | ＳＳkōshidan | SS Photon | — | — |  | et0001 item table | 2026-11-23 |
| N:item:416 | item | アロー | アロー | Arō | Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:417 | item | 金剛矢 | こんごうや | Kongōya | Diamond Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:418 | item | 炎の矢 | ほのおのや | Honōnoya | Flame Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:419 | item | 凍てつきの矢 | いてつきのや | Itetsukinoya | Frost Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:420 | item | 愛欲の矢 | あいよくのや | Aiyokunoya | Lust Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:421 | item | 睡魔の矢 | すいまのや | Suimanoya | Sleep Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:422 | item | 毒矢 | どくや | Dokuya | Poison Arrow | — | — | Atlus | et0001 item table | 2026-11-23 |
| N:item:423 | item | 破魔矢 | はまや | Hamaya | Expel Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:424 | item | 雷神矢 | らいじんや | Raijin'ya | Thunder God Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:425 | item | 天津矢 | あまつや | Amatsuya | Amatsu Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:426 | item | 殺生矢 | せっしょうや | Sesshōya | Slayer Arrow | — | — |  | et0001 item table | 2026-11-23 |
| N:item:427 | item | Ｅカートリッジ50 | Eカートリッジ50 | Ekātorijji50 | E-Cartridge 50 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:428 | item | Ｅカートリッジ100 | Eカートリッジ100 | Ekātorijji100 | E-Cartridge 100 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:429 | item | Ｅカートリッジ200 | Eカートリッジ200 | Ekātorijji200 | E-Cartridge 200 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:430 | item | Ｅカートリッジ500 | Eカートリッジ500 | Ekātorijji500 | E-Cartridge 500 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:431 | item | 九十九針 | つくもばり | Tsukumobari | 99 Needles | — | — |  | et0001 item table | 2026-11-23 |
| N:item:432 | item | 対化学戦スーツ | たいかがくせんスーツ | Taikagakusensūtsu | Chemical Warfare Suit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:433 | item | 聖衣 | せいい | Seii | Holy Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:434 | item | 全身タイツ | ぜんしんタイツ | Zenshintaitsu | Body Tights | — | — |  | et0001 item table | 2026-11-23 |
| N:item:435 | item | フロッグスーツ | フロッグスーツ | Furoggusūtsu | Frog Suit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:436 | item | ネコグルミ | ネコグルミ | Nekogurumi | Cat Suit | — | — | a cat costume | et0001 item table | 2026-11-23 |
| N:item:437 | item | 雷神のヌイグルミ | らいじんのヌイグルミ | Raijinnonuigurumi | Raijin Costume | — | — |  | et0001 item table | 2026-11-23 |
| N:item:438 | item | １０ミリ複合装甲 | １０ミリふくごうそうこう | １０mirifukugōsōkō | 10mm Composite | — | — |  | et0001 item table | 2026-11-23 |
| N:item:439 | item | ファイヤーガード | ファイヤーガード | Faiyāgādo | Fire Guard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:440 | item | セルキーの毛皮 | セルキーのけがわ | Serukīnokegawa | Selkie Pelt | — | — |  | et0001 item table | 2026-11-23 |
| N:item:441 | item | サンダーガード | サンダーガード | Sandāgādo | Thunder Guard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:442 | item | アイアンメイデン | アイアンメイデン | Aianmeiden | Iron Maiden | — | — |  | et0001 item table | 2026-11-23 |
| N:item:443 | item | ロブスター | ロブスター | Robusutā | Lobster | — | — |  | et0001 item table | 2026-11-23 |
| N:item:444 | item | ファントムクローク | ファントムクローク | Fantomukurōku | Phantom Cloak | — | — |  | et0001 item table | 2026-11-23 |
| N:item:445 | item | 業火の振袖 | ごうかのふりそで | Gōkanofurisode | Hellfire Furisode | — | — |  | et0001 item table | 2026-11-23 |
| N:item:446 | item | ３２ミリ複合装甲 | ３２ミリふくごうそうこう | ３２mirifukugōsōkō | 32mm Composite | — | — |  | et0001 item table | 2026-11-23 |
| N:item:447 | item | マキーノロッソ | マキーノロッソ | Makīnorosso | Machino Rosso | — | — | provisional. マキーノロッソ | et0001 item table | 2026-11-23 |
| N:item:448 | item | 南海フルプレイト | なんかいフルプレイト | Nankaifurupureito | Nankai Full Plate | — | — | 南海 set: "Nankai" (the South Seas) | et0001 item table | 2026-11-23 |
| N:item:449 | item | １５ミリ強化装甲 | １５ミリきょうかそうこう | １５mirikyōkasōkō | 15mm Reinforced | — | — |  | et0001 item table | 2026-11-23 |
| N:item:450 | item | 臥龍の具足 | がりゅうのぐそく | Garyūnogusoku | Hidden Dragon Armor | — | — | 臥龍 as in the skill Crouching Dragon (臥竜刹) | et0001 item table | 2026-11-23 |
| N:item:451 | item | 紅の具足 | くれないのぐそく | Kurenainogusoku | Crimson Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:452 | item | パンツァースーツ | パンツァースーツ | Pantsāsūtsu | Panzer Suit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:453 | item | 昇龍の具足 | しょうりゅうのぐそく | Shōryūnogusoku | Rising Dragon Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:454 | item | １５ミリ対雷撃装甲 | １５ミリたいらいげきそうこう | １５miritairaigekisōkō | 15mm Anti-Shock | — | — |  | et0001 item table | 2026-11-23 |
| N:item:455 | item | ヤクートアーマー | ヤクートアーマー | Yakūtoāmā | Jagd Armor | — | — | provisional. The data writes ヤクート; taken as ヤークト (Jagd), beside Panzer and Sturm. As written it is Yakut (the Siberian people) | et0001 item table | 2026-11-23 |
| N:item:456 | item | ２０ミリ精霊装甲 | ２０ミリせいれいそうこう | ２０miriseireisōkō | 20mm Spirit Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:457 | item | 不死鳥のオーラ | ふしちょうのオーラ | Fushichōnoōra | Phoenix Aura | — | — |  | et0001 item table | 2026-11-23 |
| N:item:458 | item | 漆黒の具足 | しっこくのぐそく | Shikkokunogusoku | Jet-Black Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:459 | item | アーマノイド５ | アーマノイド5 | Āmanoido5 | Armanoid 5 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:460 | item | テトラジャマー | テトラジャマー | Tetorajamā | Tetra Jammer | — | — |  | et0001 item table | 2026-11-23 |
| N:item:461 | item | 天魔の具足 | てんまのぐそく | Tenmanogusoku | Tenma Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:462 | item | 将門の具足 | まさかどのぐそく | Masakadonogusoku | Masakado's Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:463 | item | 黄帝の具足 | こうていのぐそく | Kōteinogusoku | Yellow Emperor Armor | — | — | 黄帝, the Yellow Emperor | et0001 item table | 2026-11-23 |
| N:item:464 | item | 毘沙門の具足 | びしゃもんのぐそく | Bishamonnogusoku | Bishamon Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:465 | item | 天津具足 | あまつぐそく | Amatsugusoku | Amatsu Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:466 | item | 頭部ダミー１ | — | — | Head Dummy 1 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:467 | item | 頭部ダミー２ | — | — | Head Dummy 2 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:468 | item | スカル | スカル | Sukaru | Skull | — | — |  | et0001 item table | 2026-11-23 |
| N:item:469 | item | オークヘルム | オークヘルム | Ōkuherumu | Orc Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:470 | item | ヘッドギア | ヘッドギア | Heddogia | Headgear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:471 | item | 肉仮面 | にくかめん | Nikukamen | Flesh Mask | — | — |  | et0001 item table | 2026-11-23 |
| N:item:472 | item | ヘッドガード | ヘッドガード | Heddogādo | Head Guard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:473 | item | 妖精の帽子 | ようせいのぼうし | Yōseinobōshi | Fairy Hat | — | — |  | et0001 item table | 2026-11-23 |
| N:item:474 | item | アイアンバニー | アイアンバニー | Aianbanī | Iron Bunny | — | — |  | et0001 item table | 2026-11-23 |
| N:item:475 | item | フリッツヘルム | フリッツヘルム | Furittsuherumu | Fritz Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:476 | item | ビーストチョーカー | ビーストチョーカー | Bīsutochōkā | Beast Choker | — | — |  | et0001 item table | 2026-11-23 |
| N:item:477 | item | フルフェイス | フルフェイス | Furufeisu | Full-Face | — | — |  | et0001 item table | 2026-11-23 |
| N:item:478 | item | ＴＡＮＩ仮面 | ＴＡＮＩかめん | ＴＡＮＩkamen | TANI Mask | — | — | a staff in-joke; kept | et0001 item table | 2026-11-23 |
| N:item:479 | item | ホースギア | ホースギア | Hōsugia | Horse Gear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:480 | item | ラバーマスク | ラバーマスク | Rabāmasuku | Rubber Mask | — | — |  | et0001 item table | 2026-11-23 |
| N:item:481 | item | 妖精の兜 | ようせいのかぶと | Yōseinokabuto | Fairy Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:482 | item | フェイスガード | フェイスガード | Feisugādo | Face Guard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:483 | item | ストーンヘッド | ストーンヘッド | Sutōnheddo | Stone Head | — | — |  | et0001 item table | 2026-11-23 |
| N:item:484 | item | 地獄の鉢巻き | じごくのはちまき | Jigokunohachimaki | Hell Headband | — | — |  | et0001 item table | 2026-11-23 |
| N:item:485 | item | ビーストヘルム | ビーストヘルム | Bīsutoherumu | Beast Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:486 | item | ラパイドＶ | ラパイドV | RapaidoV | Rapide V | — | — |  | et0001 item table | 2026-11-23 |
| N:item:487 | item | ホーンヘルム | ホーンヘルム | Hōnherumu | Horn Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:488 | item | アライスケルトン | アライスケルトン | Araisukeruton | Arai Skeleton | — | — |  | et0001 item table | 2026-11-23 |
| N:item:489 | item | スティールバニー | スティールバニー | Sutīrubanī | Steel Bunny | — | — |  | et0001 item table | 2026-11-23 |
| N:item:490 | item | アダマントギア | アダマントギア | Adamantogia | Adamant Gear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:491 | item | 猫又イヤー | ねこまたイヤー | Nekomataiyā | Nekomata Ears | — | — |  | et0001 item table | 2026-11-23 |
| N:item:492 | item | メタルクラウン | メタルクラウン | Metarukuraun | Metal Crown | — | — |  | et0001 item table | 2026-11-23 |
| N:item:493 | item | レッドキャップ | レッドキャップ | Reddokyappu | Red Cap | — | — |  | et0001 item table | 2026-11-23 |
| N:item:494 | item | マックスヘッド | マックスヘッド | Makkusuheddo | Max Head | — | — |  | et0001 item table | 2026-11-23 |
| N:item:495 | item | マスカレード | マスカレード | Masukarēdo | Masquerade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:496 | item | 鉄仮面 | てっかめん | Tekkamen | Iron Mask | — | — |  | et0001 item table | 2026-11-23 |
| N:item:497 | item | ガーゴイルヘッド | ガーゴイルヘッド | Gāgoiruheddo | Gargoyle Head | — | — |  | et0001 item table | 2026-11-23 |
| N:item:498 | item | ホースヘルム | ホースヘルム | Hōsuherumu | Horse Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:499 | item | 死の仮面 | しのかめん | Shinokamen | Death Mask | — | — |  | et0001 item table | 2026-11-23 |
| N:item:500 | item | ベビーフェイス | ベビーフェイス | Bebīfeisu | Baby Face | — | — |  | et0001 item table | 2026-11-23 |
| N:item:501 | item | 大顔面 | だいがんめん | Daiganmen | Big Face | — | — |  | et0001 item table | 2026-11-23 |
| N:item:502 | item | ドラゴンマスク | ドラゴンマスク | Doragonmasuku | Dragon Mask | — | — |  | et0001 item table | 2026-11-23 |
| N:item:503 | item | デモンズヘッド | デモンズヘッド | Demonzuheddo | Demon's Head | — | — |  | et0001 item table | 2026-11-23 |
| N:item:504 | item | ブレインクーラー | ブレインクーラー | Bureinkūrā | Brain Cooler | — | — |  | et0001 item table | 2026-11-23 |
| N:item:505 | item | ハロウテンプル | ハロウテンプル | Haroutenpuru | Hallow Temple | — | — | provisional. ハロウテンプル | et0001 item table | 2026-11-23 |
| N:item:506 | item | ダゴンマスク | ダゴンマスク | Dagonmasuku | Dagon Mask | — | — |  | et0001 item table | 2026-11-23 |
| N:item:507 | item | ヴァルハラヘルム | ヴァルハラヘルム | Varuharaherumu | Valhalla Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:508 | item | 黄金のたてがみ | おうごんのたてがみ | Ōgonnotategami | Golden Mane | — | — |  | et0001 item table | 2026-11-23 |
| N:item:509 | item | シュツルムヘルム | シュツルムヘルム | Shutsurumuherumu | Sturm Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:510 | item | ローズクラウン | ローズクラウン | Rōzukuraun | Rose Crown | — | — |  | et0001 item table | 2026-11-23 |
| N:item:511 | item | ヴァルキリーヘルム | ヴァルキリーヘルム | Varukirīherumu | Valkyrie Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:512 | item | ヘルメスヘルム | ヘルメスヘルム | Herumesuherumu | Hermes Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:513 | item | エーギルヘルム | エーギルヘルム | Ēgiruherumu | Aegir Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:514 | item | ギルガメシュの兜 | ギルガメシュのかぶと | Girugameshunokabuto | Gilgamesh's Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:515 | item | 朱雀の冠 | すざくのかんむり | Suzakunokanmuri | Suzaku Crown | — | — | the four gods keep their Japanese names in this set | et0001 item table | 2026-11-23 |
| N:item:516 | item | 金剛頭 | こんごうず | Kongōzu | Vajra Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:517 | item | 豊穣の兜 | ほうじょうのかぶと | Hōjōnokabuto | Helm of Plenty | — | — |  | et0001 item table | 2026-11-23 |
| N:item:518 | item | 天津兜 | あまつかぶと | Amatsukabuto | Amatsu Helm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:519 | item | 胴体ダミー２ | — | — | Body Dummy 2 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:520 | item | 胴体ダミー３ | — | — | Body Dummy 3 | — | — | cut item | et0001 item table | 2026-11-23 |
| N:item:521 | item | ガーディアンの服 | ガーディアンのふく | Gādiannofuku | Guardian Uniform | — | — |  | et0001 item table | 2026-11-23 |
| N:item:522 | item | ゴム合羽 | ゴムがっぱ | Gomugappa | Rubber Raincoat | — | — |  | et0001 item table | 2026-11-23 |
| N:item:523 | item | サバイバルベスト | サバイバルベスト | Sabaibarubesuto | Survival Vest | — | — |  | et0001 item table | 2026-11-23 |
| N:item:524 | item | 究極さらし | きゅうきょくさらし | Kyūkyokusarashi | Ultimate Sarashi | — | — |  | et0001 item table | 2026-11-23 |
| N:item:525 | item | ライダースーツ | ライダースーツ | Raidāsūtsu | Rider Suit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:526 | item | 迷彩アーマー | めいさいアーマー | Meisaiāmā | Camo Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:527 | item | 妖精のチュニック | ようせいのチュニック | Yōseinochunikku | Fairy Tunic | — | — |  | et0001 item table | 2026-11-23 |
| N:item:528 | item | ＤＢジャケット | DBジャケット | DBjaketto | DB Jacket | — | — | DB: Devil Buster | et0001 item table | 2026-11-23 |
| N:item:529 | item | レザーアーマー | レザーアーマー | Rezāāmā | Leather Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:530 | item | 小さな鎧 | ちいさなよろい | Chiisanayoroi | Small Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:531 | item | セイフジャケット | セイフジャケット | Seifujaketto | Safe Jacket | — | — |  | et0001 item table | 2026-11-23 |
| N:item:532 | item | ＤＢブルゾンモデル | DBブルゾンモデル | DBburuzonmoderu | DB Blouson Model | — | — |  | et0001 item table | 2026-11-23 |
| N:item:533 | item | ボディーアーマー | ボディーアーマー | Bodīāmā | Body Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:534 | item | ゴブリンズシェル | ゴブリンズシェル | Goburinzusheru | Goblin's Shell | — | — |  | et0001 item table | 2026-11-23 |
| N:item:535 | item | 魔法の羽根 | まほうのはね | Mahōnohane | Magic Feathers | — | — |  | et0001 item table | 2026-11-23 |
| N:item:536 | item | バールズコマンダー | バールズコマンダー | Bāruzukomandā | Baal's Commander | — | — |  | et0001 item table | 2026-11-23 |
| N:item:537 | item | ドワーフクラフト | ドワーフクラフト | Dowāfukurafuto | Dwarf Craft | — | — |  | et0001 item table | 2026-11-23 |
| N:item:538 | item | リベットショルダー | リベットショルダー | Ribettoshorudā | Rivet Shoulder | — | — |  | et0001 item table | 2026-11-23 |
| N:item:539 | item | 唐獅子の法被 | からじしのはっぴ | Karajishinohappi | Karajishi Happi | — | — |  | et0001 item table | 2026-11-23 |
| N:item:540 | item | プチレオタード | プチレオタード | Puchireotādo | Petit Leotard | — | — |  | et0001 item table | 2026-11-23 |
| N:item:541 | item | コンバットメイル | コンバットメイル | Konbattomeiru | Combat Mail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:542 | item | アゲハドレス | アゲハドレス | Agehadoresu | Ageha Dress | — | — |  | et0001 item table | 2026-11-23 |
| N:item:543 | item | ハイレグアーマー | ハイレグアーマー | Haireguāmā | High-Leg Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:544 | item | 毒蛾の羽衣 | どくがのはごろも | Dokuganohagoromo | Poison Moth Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:545 | item | スパイクアーマー | スパイクアーマー | Supaikuāmā | Spike Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:546 | item | 鉄馬甲 | てつばこう | Tetsubakō | Iron Barding | — | — |  | et0001 item table | 2026-11-23 |
| N:item:547 | item | テトラジャマイカン | テトラジャマイカン | Tetorajamaikan | Tetra Jamaican | — | — |  | et0001 item table | 2026-11-23 |
| N:item:548 | item | 愛のイバラ | あいのイバラ | Ainoibara | Thorns of Love | — | — |  | et0001 item table | 2026-11-23 |
| N:item:549 | item | カーボンアーマー | カーボンアーマー | Kābon'āmā | Carbon Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:550 | item | 青銅の鱗 | せいどうのうろこ | Seidōnōroko | Bronze Scales | — | — |  | et0001 item table | 2026-11-23 |
| N:item:551 | item | コンサバスーツ | コンサバスーツ | Konsabasūtsu | Conserva Suit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:552 | item | 血染めの羽根 | ちぞめのはね | Chizomenohane | Bloody Feathers | — | — |  | et0001 item table | 2026-11-23 |
| N:item:553 | item | ヘヴィメイル | ヘヴィメイル | Hevimeiru | Heavy Mail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:554 | item | ＤＢブルゾン | DBブルゾン | DBburuzon | DB Blouson | — | — | the jacket the hero has from his father | et0001 item table | 2026-11-23 |
| N:item:555 | item | 鋼鉄の鱗 | こうてつのうろこ | Kōtetsunōroko | Steel Scales | — | — |  | et0001 item table | 2026-11-23 |
| N:item:556 | item | 死装束 | しにしょうぞく | Shinishōzoku | Burial Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:557 | item | プチボンデージ | プチボンデージ | Puchibondēji | Petit Bondage | — | — |  | et0001 item table | 2026-11-23 |
| N:item:558 | item | 深紅の胴鎧 | しんくのどうよろい | Shinkunodōyoroi | Crimson Cuirass | — | — |  | et0001 item table | 2026-11-23 |
| N:item:559 | item | 鋼馬甲 | こうばこう | Kōbakō | Steel Barding | — | — |  | et0001 item table | 2026-11-23 |
| N:item:560 | item | メタルジャケット | メタルジャケット | Metarujaketto | Metal Jacket | — | — |  | et0001 item table | 2026-11-23 |
| N:item:561 | item | フェアリードレス | フェアリードレス | Fearīdoresu | Fairy Dress | — | — |  | et0001 item table | 2026-11-23 |
| N:item:562 | item | アダマントアーマー | アダマントアーマー | Adamantoāmā | Adamant Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:563 | item | サイバネアーマーⅡ | サイバネアーマーII | SaibaneāmāII | Cyberne Armor II | — | — |  | et0001 item table | 2026-11-23 |
| N:item:564 | item | デビルコルセット | デビルコルセット | Debirukorusetto | Devil Corset | — | — |  | et0001 item table | 2026-11-23 |
| N:item:565 | item | デモンズプレイト | デモンズプレイト | Demonzupureito | Demon's Plate | — | — |  | et0001 item table | 2026-11-23 |
| N:item:566 | item | チタンプレイツ | チタンプレイツ | Chitanpureitsu | Titanium Plates | — | — |  | et0001 item table | 2026-11-23 |
| N:item:567 | item | 炎の羽衣 | ほのおのはごろも | Honōnohagoromo | Flame Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:568 | item | 鋼鉄の棺桶 | こうてつのかんおけ | Kōtetsunokan'oke | Steel Coffin | — | — |  | et0001 item table | 2026-11-23 |
| N:item:569 | item | ナーガの鎧 | ナーガのよろい | Nāganoyoroi | Naga Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:570 | item | 燐光衣 | りんこうい | Rinkōi | Phosphor Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:571 | item | ヘビメタルジャケット | ヘビメタルジャケット | Hebimetarujaketto | Heavy Metal Jacket | — | — |  | et0001 item table | 2026-11-23 |
| N:item:572 | item | 法衣 | ほうえ | Hōe | Vestment | — | — |  | et0001 item table | 2026-11-23 |
| N:item:573 | item | アクアドレス | アクアドレス | Akuadoresu | Aqua Dress | — | — |  | et0001 item table | 2026-11-23 |
| N:item:574 | item | エアロドレス | エアロドレス | Earodoresu | Aero Dress | — | — |  | et0001 item table | 2026-11-23 |
| N:item:575 | item | シュツルムスーツ | シュツルムスーツ | Shutsurumusūtsu | Sturm Suit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:576 | item | 南海バトラーズ | — | — | Nankai Battlers | — | — |  | et0001 item table | 2026-11-23 |
| N:item:577 | item | 瘴気の衣 | しょうきのころも | Shōkinokoromo | Miasma Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:578 | item | フォースジャケット | フォースジャケット | Fōsujaketto | Force Jacket | — | — |  | et0001 item table | 2026-11-23 |
| N:item:579 | item | デビルズアーマー | デビルズアーマー | Debiruzuāmā | Devil's Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:580 | item | コズミックフェザー | コズミックフェザー | Kozumikkufezā | Cosmic Feather | — | — |  | et0001 item table | 2026-11-23 |
| N:item:581 | item | 白銀の鱗 | はくぎんのうろこ | Hakuginnōroko | Silver Scales | — | — |  | et0001 item table | 2026-11-23 |
| N:item:582 | item | 天羽衣 | あまのはごろも | Amanohagoromo | Celestial Robe | — | — |  | et0001 item table | 2026-11-23 |
| N:item:583 | item | 業火の鎧 | ごうかのよろい | Gōkanoyoroi | Hellfire Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:584 | item | ヴァルキリーメイル | ヴァルキリーメイル | Varukirīmeiru | Valkyrie Mail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:585 | item | アトムアーマー | アトムアーマー | Atomuāmā | Atom Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:586 | item | 黄金羊の毛皮 | おうごんひつじのけがわ | Ōgonhitsujinokegawa | Golden Fleece | — | — |  | et0001 item table | 2026-11-23 |
| N:item:587 | item | 黄金馬甲 | おうごんばこう | Ōgonbakō | Golden Barding | — | — |  | et0001 item table | 2026-11-23 |
| N:item:588 | item | 八雲の鎧 | やくものよろい | Yakumonoyoroi | Yakumo Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:589 | item | 黄金の鱗 | おうごんのうろこ | Ōgonnōroko | Golden Scales | — | — |  | et0001 item table | 2026-11-23 |
| N:item:590 | item | 光の羽衣 | ひかりのはごろも | Hikarinohagoromo | Robe of Light | — | — |  | et0001 item table | 2026-11-23 |
| N:item:591 | item | アーマノイドΣ | アーマノイドΣ | ĀmanoidoΣ | Armanoid Sigma | — | — | Σ is not in the half-width font; spelled out | et0001 item table | 2026-11-23 |
| N:item:592 | item | 白虎の戦衣 | びゃっこのせんい | Byakkonosen'i | Byakko Battlewear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:593 | item | 虹色の鱗 | にじいろのうろこ | Nijiironōroko | Rainbow Scales | — | — |  | et0001 item table | 2026-11-23 |
| N:item:594 | item | アーマノイドΩ | アーマノイドΩ | ĀmanoidoΩ | Armanoid Omega | — | — | Ω is not in the half-width font; spelled out | et0001 item table | 2026-11-23 |
| N:item:595 | item | アヴァロンの鎧 | アヴァロンのよろい | Avaronnoyoroi | Avalon Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:596 | item | ギガントアーマー | ギガントアーマー | Gigantoāmā | Gigant Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:597 | item | ギルガメシュの鎧 | ギルガメシュのよろい | Girugameshunoyoroi | Gilgamesh's Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:598 | item | 豊穣の鎧 | ほうじょうのよろい | Hōjōnoyoroi | Armor of Plenty | — | — |  | et0001 item table | 2026-11-23 |
| N:item:599 | item | ゾハールアーマー | ゾハールアーマー | Zohāruāmā | Zohar Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:600 | item | ヴァルハラアーマー | ヴァルハラアーマー | Varuharaāmā | Valhalla Armor | — | — |  | et0001 item table | 2026-11-23 |
| N:item:601 | item | ガイアーズチェイン | ガイアーズチェイン | Gaiāzuchein | Gaean's Chain | — | — | ガイアーズ is Gaean in Atlus terms | et0001 item table | 2026-11-23 |
| N:item:602 | item | 天津鎧 | あまつよろい | Amatsuyoroi | Amatsu Cuirass | — | — |  | et0001 item table | 2026-11-23 |
| N:item:603 | item | 脂ぎった篭手 | あぶらぎったこて | Aburagittakote | Greasy Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:604 | item | レザーグラブ | レザーグラブ | Rezāgurabu | Leather Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:605 | item | カイザーナックル | カイザーナックル | Kaizānakkuru | Kaiser Knuckle | — | — |  | et0001 item table | 2026-11-23 |
| N:item:606 | item | 小さな篭手 | ちいさなこて | Chiisanakote | Small Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:607 | item | ＤＢグラブ | DBグラブ | DBgurabu | DB Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:608 | item | バクラー | バクラー | Bakurā | Buckler | — | — |  | et0001 item table | 2026-11-23 |
| N:item:609 | item | ハイパー軍手 | ハイパーぐんて | Haipāgunte | Hyper Work Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:610 | item | ジキタリス | ジキタリス | Jikitarisu | Digitalis | — | — |  | et0001 item table | 2026-11-23 |
| N:item:611 | item | スチールシールド | スチールシールド | Suchīrushīrudo | Steel Shield | — | — |  | et0001 item table | 2026-11-23 |
| N:item:612 | item | マジックミトン | マジックミトン | Majikkumiton | Magic Mittens | — | — |  | et0001 item table | 2026-11-23 |
| N:item:613 | item | ドーマン手袋 | ドーマンてぶくろ | Dōmantebukuro | Doman Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:614 | item | メタルグラブ | メタルグラブ | Metarugurabu | Metal Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:615 | item | ガントレット | ガントレット | Gantoretto | Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:616 | item | 鱗の篭手 | うろこのこて | Urokonokote | Scale Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:617 | item | アイアンクロー | アイアンクロー | Aiankurō | Iron Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:618 | item | 風の翼 | かぜのつばさ | Kazenotsubasa | Wings of Wind | — | — |  | et0001 item table | 2026-11-23 |
| N:item:619 | item | 猿の手 | さるのて | Sarunote | Monkey's Paw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:620 | item | ビッグハンド | ビッグハンド | Bigguhando | Big Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:621 | item | ハイテックグラブ | ハイテックグラブ | Haitekkugurabu | Hi-Tech Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:622 | item | 猫又グローブ | ねこまたグローブ | Nekomatagurōbu | Nekomata Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:623 | item | アクアハンド | アクアハンド | Akuahando | Aqua Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:624 | item | アームブースター | アームブースター | Āmubūsutā | Arm Booster | — | — |  | et0001 item table | 2026-11-23 |
| N:item:625 | item | 愛の翼 | あいのつばさ | Ainotsubasa | Wings of Love | — | — |  | et0001 item table | 2026-11-23 |
| N:item:626 | item | ジャミングアーム | ジャミングアーム | Jaminguāmu | Jamming Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:627 | item | アダマントアーム | アダマントアーム | Adamantoāmu | Adamant Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:628 | item | デモンスハンド | デモンスハンド | Demonsuhando | Demon's Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:629 | item | サイバーアーム | サイバーアーム | Saibāāmu | Cyber Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:630 | item | ジャイアントハンド | ジャイアントハンド | Jaiantohando | Giant Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:631 | item | デミアンハンズ | デミアンハンズ | Demianhanzu | Demian Hands | — | — |  | et0001 item table | 2026-11-23 |
| N:item:632 | item | ドラウプニル | ドラウプニル | Doraupuniru | Draupnir | — | — |  | et0001 item table | 2026-11-23 |
| N:item:633 | item | 光の翼 | ひかりのつばさ | Hikarinotsubasa | Wings of Light | — | — |  | et0001 item table | 2026-11-23 |
| N:item:634 | item | ゴールドフィンガー | ゴールドフィンガー | Gōrudofingā | Goldfinger | — | — |  | et0001 item table | 2026-11-23 |
| N:item:635 | item | 南海ガントレット | なんかいガントレット | Nankaigantoretto | Nankai Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:636 | item | メイニアハンズ | メイニアハンズ | Meiniahanzu | Mania Hands | — | — |  | et0001 item table | 2026-11-23 |
| N:item:637 | item | 業火の籠手 | ごうかのこて | Gōkanokote | Hellfire Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:638 | item | 時の翼 | ときのつばさ | Tokinotsubasa | Wings of Time | — | — |  | et0001 item table | 2026-11-23 |
| N:item:639 | item | シュツルムグラブ | シュツルムグラブ | Shutsurumugurabu | Sturm Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:640 | item | 漆黒の手袋 | しっこくのてぶくろ | Shikkokunotebukuro | Jet-Black Gloves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:641 | item | 青龍の篭手 | せいりゅうのこて | Seiryūnokote | Seiryu Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:642 | item | ヴァルキリーアーム | ヴァルキリーアーム | Varukirīāmu | Valkyrie Arm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:643 | item | デスフィンガー | デスフィンガー | Desufingā | Death Finger | — | — |  | et0001 item table | 2026-11-23 |
| N:item:644 | item | アグニの手 | アグニのて | Aguninote | Agni's Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:645 | item | 豊穣の篭手 | ほうじょうのこて | Hōjōnokote | Gauntlets of Plenty | — | — | 豊穣, an abundant harvest | et0001 item table | 2026-11-23 |
| N:item:646 | item | ギルガメシュの篭手 | ギルガメシュのこて | Girugameshunokote | Gilgamesh's Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:647 | item | 天津篭手 | あまつこて | Amatsukote | Amatsu Gauntlets | — | — |  | et0001 item table | 2026-11-23 |
| N:item:648 | item | ヌァザの手 | ヌァザのて | Nuazanote | Nuada's Hand | — | — |  | et0001 item table | 2026-11-23 |
| N:item:649 | item | ひよこサンダル | ひよこサンダル | Hiyokosandaru | Chick Sandals | — | — |  | et0001 item table | 2026-11-23 |
| N:item:650 | item | レザーサンダル | レザーサンダル | Rezāsandaru | Leather Sandals | — | — |  | et0001 item table | 2026-11-23 |
| N:item:651 | item | 小さなブーツ | ちいさなブーツ | Chiisanabūtsu | Small Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:652 | item | レザーブーツ | レザーブーツ | Rezābūtsu | Leather Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:653 | item | セイフブーツ | セイフブーツ | Seifubūtsu | Safe Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:654 | item | ジャングルブーツ | ジャングルブーツ | Jangurubūtsu | Jungle Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:655 | item | ＤＢブーツ | DBブーツ | DBbūtsu | DB Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:656 | item | 鉛の蹄鉄 | なまりのていてつ | Namarinoteitetsu | Lead Horseshoes | — | — |  | et0001 item table | 2026-11-23 |
| N:item:657 | item | エーテルブーツ | エーテルブーツ | Ēterubūtsu | Ether Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:658 | item | アタックブーツ | アタックブーツ | Atakkubūtsu | Attack Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:659 | item | クロウブラッド | クロウブラッド | Kurouburaddo | Blood Claw | — | — | クロウ is claw: the description calls it a bird's talon always stained with blood | et0001 item table | 2026-11-23 |
| N:item:660 | item | ワイルドレッグス | ワイルドレッグス | Wairudoreggusu | Wild Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:661 | item | ラトルテイル | ラトルテイル | Ratoruteiru | Rattle Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:662 | item | 妖精の靴 | ようせいのくつ | Yōseinokutsu | Fairy Shoes | — | — |  | et0001 item table | 2026-11-23 |
| N:item:663 | item | スケイルテイル | スケイルテイル | Sukeiruteiru | Scale Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:664 | item | ビッグフット | ビッグフット | Biggufutto | Big Foot | — | — |  | et0001 item table | 2026-11-23 |
| N:item:665 | item | イーグルクロウ | イーグルクロウ | Īgurukurou | Eagle Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:666 | item | ジェットブーツ | ジェットブーツ | Jettobūtsu | Jet Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:667 | item | バイオブーツ | バイオブーツ | Baiobūtsu | Bio Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:668 | item | スカイヒール | スカイヒール | Sukaihīru | Sky Heels | — | — |  | et0001 item table | 2026-11-23 |
| N:item:669 | item | 超鉄下駄 | ちょうてつげた | Chōtetsugeta | Super Iron Geta | — | — |  | et0001 item table | 2026-11-23 |
| N:item:670 | item | テトラレッグス | テトラレッグス | Tetorareggusu | Tetra Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:671 | item | ＴＡＫＡＩブーツ | TAKAIブーツ | TAKAIbūtsu | TAKAI Boots | — | — | a staff in-joke; kept | et0001 item table | 2026-11-23 |
| N:item:672 | item | ヘビメタ蹄鉄 | ヘビメタていてつ | Hebimetateitetsu | Heavy Metal Horseshoes | — | — | the pun on ヘビメタ kept | et0001 item table | 2026-11-23 |
| N:item:673 | item | 鋼鱗長尾 | こうりんちょうび | Kōrinchōbi | Steel Scale Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:674 | item | アサシンブーツ | アサシンブーツ | Asashinbūtsu | Assassin Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:675 | item | レオレッグス | レオレッグス | Reoreggusu | Leo Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:676 | item | 韋駄天の脚絆 | いだてんのきゃはん | Idatennokyahan | Idaten Gaiters | — | — |  | et0001 item table | 2026-11-23 |
| N:item:677 | item | レッグチャージャー | レッグチャージャー | Regguchājā | Leg Charger | — | — |  | et0001 item table | 2026-11-23 |
| N:item:678 | item | メタレッグス | メタレッグス | Metareggusu | Meta Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:679 | item | デビルパンプス | デビルパンプス | Debirupanpusu | Devil Pumps | — | — |  | et0001 item table | 2026-11-23 |
| N:item:680 | item | テイルハーケン | テイルハーケン | Teiruhāken | Tail Haken | — | — |  | et0001 item table | 2026-11-23 |
| N:item:681 | item | クラッシャーブー | クラッシャーブー | Kurasshābū | Crusher Boots | — | — | the data cuts the name short (クラッシャーブー) | et0001 item table | 2026-11-23 |
| N:item:682 | item | サイバネレッグス | サイバネレッグス | Saibanereggusu | Cyberne Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:683 | item | 風切りの尾 | かざきりのお | Kazakirinō | Wind-Cutter Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:684 | item | ヴィーザルブーツ | ヴィーザルブーツ | Vīzarubūtsu | Vidar Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:685 | item | ダンシングヒール | ダンシングヒール | Danshinguhīru | Dancing Heels | — | — |  | et0001 item table | 2026-11-23 |
| N:item:686 | item | 天駆蹄鉄 | てんくていてつ | Tenkuteitetsu | Sky-Run Horseshoes | — | — |  | et0001 item table | 2026-11-23 |
| N:item:687 | item | ビーストレッグス | ビーストレッグス | Bīsutoreggusu | Beast Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:688 | item | ファイアークロウ | ファイアークロウ | Faiākurou | Fire Claw | — | — |  | et0001 item table | 2026-11-23 |
| N:item:689 | item | アストラルブーツ | アストラルブーツ | Asutorarubūtsu | Astral Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:690 | item | デモンズブーツ | デモンズブーツ | Demonzubūtsu | Demon's Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:691 | item | 卑弥呼のサンダル | ひみこのサンダル | Himikonosandaru | Himiko's Sandals | — | — |  | et0001 item table | 2026-11-23 |
| N:item:692 | item | ハリケーンテイル | ハリケーンテイル | Harikēnteiru | Hurricane Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:693 | item | 光陰の蹄鉄 | こういんのていてつ | Kōinnoteitetsu | Horseshoes of Time | — | — |  | et0001 item table | 2026-11-23 |
| N:item:694 | item | ドラゴンテイル | ドラゴンテイル | Doragonteiru | Dragon Tail | — | — |  | et0001 item table | 2026-11-23 |
| N:item:695 | item | モビルブーツ | モビルブーツ | Mobirubūtsu | Mobile Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:696 | item | ドラゴンレッグス | ドラゴンレッグス | Doragonreggusu | Dragon Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:697 | item | シュツルムヒール | シュツルムヒール | Shutsurumuhīru | Sturm Heels | — | — |  | et0001 item table | 2026-11-23 |
| N:item:698 | item | グリフォンクロウ | グリフォンクロウ | Gurifonkurou | Gryphon Claw | — | — | Atlus spelling of グリフォン | et0001 item table | 2026-11-23 |
| N:item:699 | item | エルメスのサンダル | エルメスのサンダル | Erumesunosandaru | Hermes' Sandals | — | — |  | et0001 item table | 2026-11-23 |
| N:item:700 | item | トランプブーツ | トランプブーツ | Toranpubūtsu | Trample Boots | — | — | トランプ read as tramp: the description calls them giant boots for stomping | et0001 item table | 2026-11-23 |
| N:item:701 | item | ガイアレッグス | ガイアレッグス | Gaiareggusu | Gaia Legs | — | — |  | et0001 item table | 2026-11-23 |
| N:item:702 | item | フィーンドブーツ | フィーンドブーツ | Fīndobūtsu | Fiend Boots | — | — |  | et0001 item table | 2026-11-23 |
| N:item:703 | item | ギルガメシュの脚甲 | ギルガメシュのきゃっこう | Girugameshunokyakkō | Gilgamesh's Greaves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:704 | item | 豊穣の脚甲 | ほうじょうのきゃっこう | Hōjōnokyakkō | Greaves of Plenty | — | — |  | et0001 item table | 2026-11-23 |
| N:item:705 | item | 天津脚甲 | あまつきゃっこう | Amatsukyakkō | Amatsu Greaves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:706 | item | 玄武の脚甲 | げんぶのきゃっこう | Genbunokyakkō | Genbu Greaves | — | — |  | et0001 item table | 2026-11-23 |
| N:item:707 | item | アミュレット | アミュレット | Amyuretto | Amulet | — | — |  | et0001 item table | 2026-11-23 |
| N:item:708 | item | 八尺瓊勾玉 | やさかにのまがたま | Yasakaninomagatama | Yasakani Magatama | — | — | one of the three regalia | et0001 item table | 2026-11-23 |
| N:item:709 | item | 八咫鏡 | やたのかがみ | Yatanokagami | Yata Mirror | — | — | one of the three regalia | et0001 item table | 2026-11-23 |
| N:item:710 | item | ロザリオ | ロザリオ | Rozario | Rosary | — | — |  | et0001 item table | 2026-11-23 |
| N:item:711 | item | 白のタリスマン | しろのタリスマン | Shironotarisuman | White Talisman | — | — |  | et0001 item table | 2026-11-23 |
| N:item:712 | item | 黒のタリスマン | くろのタリスマン | Kuronotarisuman | Black Talisman | — | — |  | et0001 item table | 2026-11-23 |
| N:item:713 | item | ペンタグラム | ペンタグラム | Pentaguramu | Pentagram | — | — |  | et0001 item table | 2026-11-23 |
| N:item:714 | item | 銀のヒランヤ | ぎんのヒランヤ | Ginnohiran'ya | Silver Hiranya | — | — |  | et0001 item table | 2026-11-23 |
| N:item:715 | item | 太宰府の御守り | だざいふのおまもり | Dazaifunōmamori | Dazaifu Charm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:716 | item | 銀の腕時計 | ぎんのうでどけい | Ginnōdedokei | Silver Watch | — | — |  | et0001 item table | 2026-11-23 |
| N:item:717 | item | 銀の十字架 | ぎんのじゅうじか | Ginnojūjika | Silver Cross | — | — |  | et0001 item table | 2026-11-23 |
| N:item:718 | item | 父の腕時計 | ちちのうでどけい | Chichinōdedokei | Father's Watch | — | — |  | et0001 item table | 2026-11-23 |
| N:item:719 | item | 英美の指輪 | えみのゆびわ | Eminoyubiwa | Emi's Ring | — | — |  | et0001 item table | 2026-11-23 |
| N:item:720 | item | ブレスレット | ブレスレット | Buresuretto | Bracelet | — | — |  | et0001 item table | 2026-11-23 |
| N:item:721 | item | 琥珀のブローチ | こはくのブローチ | Kohakunoburōchi | Amber Brooch | — | — |  | et0001 item table | 2026-11-23 |
| N:item:722 | item | 銀のイヤリング | ぎんのイヤリング | Ginnoiyaringu | Silver Earrings | — | — |  | et0001 item table | 2026-11-23 |
| N:item:723 | item | 紫水晶のペンダント | むらさきすいしょうのペンダント | Murasakisuishōnopendanto | Amethyst Pendant | — | — |  | et0001 item table | 2026-11-23 |
| N:item:724 | item | 使用せず２ | — | — | Unused 2 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:725 | item | 鬼子母神の御守り | きしもじんのおまもり | Kishimojinnōmamori | Kishimojin Charm | — | — |  | et0001 item table | 2026-11-23 |
| N:item:726 | item | 龍宝珠 | りゅうほうじゅ | Ryūhōju | Dragon Jewel | — | — |  | et0001 item table | 2026-11-23 |
| N:item:727 | item | アタックビット | アタックビット | Atakkubitto | Attack Bit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:728 | item | プロテクトビット | プロテクトビット | Purotekutobitto | Protect Bit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:729 | item | バリアーユニット | バリアーユニット | Bariāyunitto | Barrier Unit | — | — |  | et0001 item table | 2026-11-23 |
| N:item:730 | item | サイトデバイス | サイトデバイス | Saitodebaisu | Sight Device | — | — |  | et0001 item table | 2026-11-23 |
| N:item:731 | item | 使用せず３ | — | — | Unused 3 | — | — |  | et0001 item table | 2026-11-23 |
| N:item:732 | item | Ａ.Ｒ.デバイス | A.R.デバイス | A.R.debaisu | A.R. Device | — | — |  | et0001 item table | 2026-11-23 |
| N:item:733 | item | ニュートンブレイド | ニュートンブレイド | Nyūtonbureido | Newton Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:734 | item | ＤＢブレイド | DBブレイド | DBbureido | DB Blade | — | — |  | et0001 item table | 2026-11-23 |
| N:item:735 | item | ヒートバトン | ヒートバトン | Hītobaton | Heat Baton | — | — |  | et0001 item table | 2026-11-23 |
| N:item:736 | item | ＤＢナイフ | DBナイフ | DBnaifu | DB Knife | — | — |  | et0001 item table | 2026-11-23 |
| N:item:737 | item | ビッグジャック | ビッグジャック | Biggujakku | Big Jack | — | — |  | et0001 item table | 2026-11-23 |
| N:item:738 | item | スパイクウィッブ | スパイクウィッブ | Supaikuwibbu | Spike Whip | — | — |  | et0001 item table | 2026-11-23 |
| N:item:739 | item | チェーンウィッブ | チェーンウィッブ | Chēn'wibbu | Chain Whip | — | — |  | et0001 item table | 2026-11-23 |
| N:item:740 | item | 聖王の剣 | せいおうのけん | Seiōnoken | Holy King's Sword | — | — |  | et0001 item table | 2026-11-23 |
| N:item:741 | item | 女王の槍 | じょおうのやり | Joōnoyari | Queen's Spear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:742 | item | 死の槍 | しのやり | Shinoyari | Death Spear | — | — |  | et0001 item table | 2026-11-23 |
| N:item:743 | item | 黄泉の鋏み | よみのはさみ | Yominohasami | Shears of Yomi | — | — |  | et0001 item table | 2026-11-23 |
| N:item:744 | item | ニュートロン | ニュートロン | Nyūtoron | Neutron | — | — | Newton's laser gun; a pun on his name | et0001 item table | 2026-11-23 |

## Areas (dungeon and town maps)

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:area:m0000 | place | 初台ｼｪﾙﾀｰ | はつだい シェルター | Hatsudai Sherutā | Hatsudai Shelter | — | — | the home shelter | m* area records | 2026-11-23 |
| N:area:m0001 | place | ﾊﾞｰﾁｬﾀﾞﾝｼﾞｮﾝ | バーチャ ダンジョン | Bācha Danjon | Virtual Dungeon | — | — | the training room's dungeon | m* area records | 2026-11-23 |
| N:area:m0002 | place | 亜空間 | あくうかん | Akūkan | Subspace | — | — |  | m* area records | 2026-11-23 |
| N:area:m0003 | place | 東郷神社地下 | とうごうじんじゃ ちか | Tōgōjinja Chika | Togo Shrine Underground | — | — | short form "Under Togo Shrine" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0004 | place | 労働キャンプ代々木 | ろうどうキャンプ よよぎ | Rōdōkyanpu Yoyogi | Yoyogi Labor Camp | — | — | English order: place first | m* area records | 2026-11-23 |
| N:area:m0005 | place | (blank) | — | — | (blank) | — | — | blank in the data | m* area records | 2026-11-23 |
| N:area:m0006 | place | 新宿地下街 | しんじゅく ちかがい | Shinjuku Chikagai | Shinjuku Underground Mall | — | — | short form "Shinjuku Underground" for the 20-cell location caption; 地下街 is "X Underground Mall", short form "X Underground" | m* area records | 2026-11-23 |
| N:area:m0007 | place | 新宿地下道 | しんじゅく ちかどう | Shinjuku Chikadō | Shinjuku Underpass | — | — |  | m* area records | 2026-11-23 |
| N:area:m0008 | place | 新宿地下道 | しんじゅく ちかどう | Shinjuku Chikadō | Shinjuku Underpass | — | — |  | m* area records | 2026-11-23 |
| N:area:m0009 | place | 新宿都庁 | しんじゅく とちょう | Shinjuku Tochō | Shinjuku Tocho | — | — | provisional. 都庁, the Tokyo Metropolitan Government Building; "Tocho" is what Tokyo English speakers call it and it fits the name field. First mention in dialogue is glossed (style guide, cultural terms) | m* area records | 2026-11-23 |
| N:area:m000a | place | マイシテー | マイシテー | Maishitē | My Citee | — | — | provisional. Parody of the Shinjuku station building My City (マイシティ), with the last vowel drawled; near-miss spelling kept | m* area records | 2026-11-23 |
| N:area:m000b | place | 慶王ルミネ | けいおう ルミネ | Keiō Rumine | Keioh Lumine | — | — | provisional. Parody of Keio and Lumine: 慶王 for 京王, same sound. The kanji swap cannot show in Latin letters, so the spelling is a near miss | m* area records | 2026-11-23 |
| N:area:m000c | place | 黄泉比良坂 | よもつひらさか | Yomotsuhirasaka | Yomotsu Hirasaka | — | — | Atlus (Persona 4). The slope to the land of the dead | m* area records | 2026-11-23 |
| N:area:m000d | place | 御田急ハルク | おだきゅう ハルク | Odakyū Haruku | Odakyu Hulk | — | — | provisional. Parody of Odakyu HALC: 御田急 for 小田急, same sound; ハルク read as Hulk gives the near miss. Reading of 御田急 unverified | m* area records | 2026-11-23 |
| N:area:m000e | place | オリンピックプール | オリンピックプール | Orinpikkupūru | Olympic Pool | — | — |  | m* area records | 2026-11-23 |
| N:area:m000f | place | オリンピックプール | オリンピックプール | Orinpikkupūru | Olympic Pool | — | — |  | m* area records | 2026-11-23 |
| N:area:m0010 | place | 原宿ｼｪﾙﾀｰ | はらじゅく シェルター | Harajuku Sherutā | Harajuku Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0011 | place | ミレニアム　総本山 | ミレニアム そうほんざん | Mireniamu Sōhonzan | Millennium Head Temple | — | — | short form "Millennium Temple" for the 20-cell location caption; 総本山: the head temple of a sect | m* area records | 2026-11-23 |
| N:area:m0012 | place | シャンシャンシティ | シャンシャンシティ | Shanshanshiti | Shanshan City | — | — | parody of Sunshine City in Ikebukuro; kept as written | m* area records | 2026-11-23 |
| N:area:m0013 | place | シャンシャンシティ | シャンシャンシティ | Shanshanshiti | Shanshan City | — | — |  | m* area records | 2026-11-23 |
| N:area:m0014 | place | 市ヶ谷ｼｪﾙﾀｰ | いちがや シェルター | Ichigaya Sherutā | Ichigaya Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0015 | place | 東京タワー | とうきょう タワー | Tōkyō Tawā | Tokyo Tower | — | — |  | m* area records | 2026-11-23 |
| N:area:m0016 | place | 御茶ﾉ水ｼｪﾙﾀｰ | おちゃのみず シェルター | Ochanomizu Sherutā | Ochanomizu Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0017 | place | 地下鉄大手町駅 | ちかてつ おおてまち えき | Chikatetsu Ōtemachi Eki | Otemachi Subway Station | — | — | short form "Otemachi Station" for the 20-cell location caption; 地下鉄X駅 is "X Subway Station", short form "X Station" | m* area records | 2026-11-23 |
| N:area:m0018 | place | ミレニアム　総本山 | ミレニアム そうほんざん | Mireniamu Sōhonzan | Millennium Head Temple | — | — | short form "Millennium Temple" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0019 | place | 八重洲地下街 | やえす ちかがい | Yaesu Chikagai | Yaesu Underground Mall | — | — | short form "Yaesu Underground" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m001a | place | 銀座地下街 | ぎんざ ちかがい | Ginza Chikagai | Ginza Underground Mall | — | — | short form "Ginza Underground" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m001b | place | 神田地下街 | かんだ ちかがい | Kanda Chikagai | Kanda Underground Mall | — | — | short form "Kanda Underground" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m001c | place | 地下鉄御茶ノ水駅 | ちかてつ おちゃのみず えき | Chikatetsu Ochanomizu Eki | Ochanomizu Subway Station | — | — | short form "Ochanomizu Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m001d | place | 上野神殿 | うえの しんでん | Ueno Shinden | Ueno Temple | — | — | 神殿: a temple of the Baal cult, not a Buddhist one | m* area records | 2026-11-23 |
| N:area:m001e | place | 地下鉄新橋駅 | ちかてつ しんばし えき | Chikatetsu Shinbashi Eki | Shinbashi Subway Station | — | — | short form "Shinbashi Station" for the 20-cell location caption; ん is always n (style guide); signage has Shimbashi | m* area records | 2026-11-23 |
| N:area:m001f | place | 秋葉原駅ビル | あきはばら えきビル | Akihabara Ekibiru | Akihabara Station Building | — | — | short form "Akihabara Sta. Bldg" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0020 | place | バール教団　総本部 | バールきょうだん そうほんぶ | Bārukyōdan Sōhonbu | Baal Cult Headquarters | — | — | short form "Baal Cult HQ" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0021 | place | アメ屋プラザ | アメや プラザ | Ameya Puraza | Ameya Plaza | — | — | parody of Ameyoko; kept as written | m* area records | 2026-11-23 |
| N:area:m0022 | place | 地下鉄上野駅 | ちかてつ うえの えき | Chikatetsu Ueno Eki | Ueno Subway Station | — | — | short form "Ueno Station" for the 20-cell location caption; shortened with the other subway stations | m* area records | 2026-11-23 |
| N:area:m0023 | place | 御花屋敷 | おはなやしき | Ohanayashiki | Ohana Yashiki | — | — | provisional. Parody of the Asakusa amusement park Hanayashiki with an added 御; reading unverified | m* area records | 2026-11-23 |
| N:area:m0024 | place | 御花屋敷 | おはなやしき | Ohanayashiki | Ohana Yashiki | — | — |  | m* area records | 2026-11-23 |
| N:area:m0025 | place | 浅草地下鉄　ビル | あさくさ ちかてつ ビル | Asakusa Chikatetsu Biru | Asakusa Subway Building | — | — | short form "Asakusa Subway Bldg" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0026 | place | 地下鉄浅草駅 | ちかてつ あさくさ えき | Chikatetsu Asakusa Eki | Asakusa Subway Station | — | — | short form "Asakusa Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0027 | place | 地下鉄霞ヶ関駅 | ちかてつ かすみがせき えき | Chikatetsu Kasumigaseki Eki | Kasumigaseki Subway Station | — | — | short form "Kasumigaseki Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0028 | place | 渋谷 | しぶや | Shibuya | Shibuya | — | — |  | m* area records | 2026-11-23 |
| N:area:m0029 | place | 品川ホテル | しながわ ホテル | Shinagawa Hoteru | Shinagawa Hotel | — | — |  | m* area records | 2026-11-23 |
| N:area:m002a | place | 品川水族館 | しながわ すいぞくかん | Shinagawa Suizokukan | Shinagawa Aquarium | — | — |  | m* area records | 2026-11-23 |
| N:area:m002b | place | 品川ホテル | しながわ ホテル | Shinagawa Hoteru | Shinagawa Hotel | — | — |  | m* area records | 2026-11-23 |
| N:area:m002c | place | 地下鉄六本木駅 | ちかてつ ろっぽんぎ えき | Chikatetsu Roppongi Eki | Roppongi Subway Station | — | — | short form "Roppongi Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m002d | place | 大歓楽街 | だいかんらくがい | Daikanrakugai | Grand Pleasure Quarter | — | — | short form "Pleasure Quarter" for the 20-cell location caption; provisional. Reading unverified | m* area records | 2026-11-23 |
| N:area:m002e | place | 六本木 | ろっぽんぎ | Roppongi | Roppongi | — | — |  | m* area records | 2026-11-23 |
| N:area:m002f | place | 邪教の殿堂 | じゃきょうのでんどう | Jakyōnodendō | Hall of Shadows | — | — | provisional. 邪教の殿堂, a second fusion site; formed on Atlus "Cathedral of Shadows" (邪教の館) | m* area records | 2026-11-23 |
| N:area:m0030 | place | 渋谷 | しぶや | Shibuya | Shibuya | — | — |  | m* area records | 2026-11-23 |
| N:area:m0031 | place | バール教団　支部 | バールきょうだん しぶ | Bārukyōdan Shibu | Baal Cult Branch | — | — |  | m* area records | 2026-11-23 |
| N:area:m0032 | place | 母なる金星 | ははなるきんせい | Hahanarukinsei | Mother Venus | — | — | the sect and its head temple | m* area records | 2026-11-23 |
| N:area:m0033 | place | イシュタルの槌 | イシュタルのつち | Ishutarunotsuchi | Hammer of Ishtar | — | — | the sect and its head temple | m* area records | 2026-11-23 |
| N:area:m0034 | place | 恵比寿ガーデン | えびす ガーデン | Ebisu Gāden | Ebisu Garden | — | — |  | m* area records | 2026-11-23 |
| N:area:m0035 | place | バエル城 | バエルじょう | Baerujō | Bael's Castle | — | — | バエル is Bael, バール is Baal: the two are kept apart as in the Japanese | m* area records | 2026-11-23 |
| N:area:m0036 | place | 高天原 | たかまがはら | Takamagahara | Takamagahara | — | — | the High Plain of Heaven; kept in Japanese, glossed at first mention | m* area records | 2026-11-23 |
| N:area:m0037 | place | 中有 | ちゅうう | Chūu | Chuu | — | — | provisional. 中有, the state between death and rebirth (Sanskrit antarabhava, Tibetan bardo). Kept in Japanese like Yomi and Takamagahara and glossed in dialogue. Alternative for the owner: "the Bardo" | m* area records | 2026-11-23 |
| N:area:m0038 | place | 黄泉 | よみ | Yomi | Yomi | — | — | the land of the dead; kept in Japanese | m* area records | 2026-11-23 |
| N:area:m0039 | place | 有楽町線 | ゆうらくちょうせん | Yūrakuchōsen | Yurakucho Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m003a | place | 地下鉄東池袋駅 | ちかてつ ひがしいけぶくろ えき | Chikatetsu Higashi-Ikebukuro Eki | Higashi-Ikebukuro Subway Station | — | — | short form "Higashi-Ikebukuro" for the 20-cell location caption; even Sta. does not fit | m* area records | 2026-11-23 |
| N:area:m003b | place | 地下鉄護国寺駅 | ちかてつ ごこくじ えき | Chikatetsu Gokokuji Eki | Gokokuji Subway Station | — | — | short form "Gokokuji Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m003c | place | 地下鉄飯田橋駅 | ちかてつ いいだばし えき | Chikatetsu Iidabashi Eki | Iidabashi Subway Station | — | — | short form "Iidabashi Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m003d | place | 千代田線 | ちよだせん | Chiyodasen | Chiyoda Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m003e | place | 明治神宮前駅 | めいじじんぐうまえ えき | Meiji-Jingūmae Eki | Meiji-Jingumae Station | — | — | short form "Meiji-Jingumae Sta." for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m003f | place | 丸ノ内線 | まるのうちせん | Marunōchisen | Marunouchi Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m0040 | place | 地下鉄千駄木駅 | ちかてつ せんだぎ えき | Chikatetsu Sendagi Eki | Sendagi Subway Station | — | — | short form "Sendagi Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0041 | place | 銀座線 | ぎんざせん | Ginzasen | Ginza Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m0042 | place | 品川水族館駅 | しながわ すいぞくかん えき | Shinagawa Suizokukan Eki | Shinagawa Aquarium Station | — | — | short form "Aquarium Station" for the 20-cell location caption; the aquarium itself is Shinagawa Aquarium (m002a) | m* area records | 2026-11-23 |
| N:area:m0043 | place | 日比谷線 | ひびやせん | Hibiyasen | Hibiya Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m0044 | place | 日比谷線 | ひびやせん | Hibiyasen | Hibiya Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m0045 | place | 地下鉄三ノ輪駅 | ちかてつ みのわ えき | Chikatetsu Minowa Eki | Minowa Subway Station | — | — | short form "Minowa Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0046 | place | 芝浦埠頭駅 | しばうら ふとう えき | Shibaura Futō Eki | Shibaura Pier Station | — | — | short form "Shibaura Pier Sta." for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0047 | place | 地下鉄秋葉原駅 | ちかてつ あきはばら えき | Chikatetsu Akihabara Eki | Akihabara Subway Station | — | — | short form "Akihabara Station" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0048 | place | 臨海新交通 | りんかい しんこうつう | Rinkai Shinkōtsū | Rinkai New Transit | — | — | a fictional waterfront line; Rinkai kept as a name | m* area records | 2026-11-23 |
| N:area:m0049 | place | 目白不動 | めじろ ふどう | Mejiro Fudō | Mejiro Fudo | — | — | the five Fudo temples (五色不動, Goshiki Fudo): white, blue, red, yellow, black eyes | m* area records | 2026-11-23 |
| N:area:m004a | place | 目青不動 | めあお ふどう | Meao Fudō | Meao Fudo | — | — |  | m* area records | 2026-11-23 |
| N:area:m004b | place | 目赤不動 | めあか ふどう | Meaka Fudō | Meaka Fudo | — | — |  | m* area records | 2026-11-23 |
| N:area:m004c | place | 目黄不動 | めき ふどう | Meki Fudō | Meki Fudo | — | — |  | m* area records | 2026-11-23 |
| N:area:m004d | place | 目黒不動 | めぐろ ふどう | Meguro Fudō | Meguro Fudo | — | — |  | m* area records | 2026-11-23 |
| N:area:m004e | place | 来てはいけない所 | きてはいけないところ | Kitehaikenaitokoro | Forbidden Place | — | — | debug area ("the place you must not come to") | m* area records | 2026-11-23 |
| N:area:m004f | place | 護国寺 | ごこくじ | Gokokuji | Gokokuji Temple | — | — | a real temple: name kept whole, "Temple" added (GSI practice) | m* area records | 2026-11-23 |
| N:area:m0050 | place | 銀座線 | ぎんざせん | Ginzasen | Ginza Line | — | — |  | m* area records | 2026-11-23 |
| N:area:m0051 | place | 代々木公園駅 | よよぎこうえん えき | Yoyogi-Kōen Eki | Yoyogi-Koen Station | — | — |  | m* area records | 2026-11-23 |
| N:area:m0052 | place | 戸山ｼｪﾙﾀｰ | とやま シェルター | Toyama Sherutā | Toyama Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0053 | place | ミレニアム　病院 | ミレニアム びょういん | Mireniamu Byōin | Millennium Hospital | — | — |  | m* area records | 2026-11-23 |
| N:area:m0055 | place | 築地本願寺 | つきじ ほんがんじ | Tsukiji Honganji | Tsukiji Honganji | — | — |  | m* area records | 2026-11-23 |
| N:area:m0056 | place | 臨海ｺﾛｼｱﾑ | りんかい コロシアム | Rinkai Koroshiamu | Rinkai Coliseum | — | — |  | m* area records | 2026-11-23 |
| N:area:m0057 | place | (blank) | — | — | (blank) | — | — | blank in the data | m* area records | 2026-11-23 |
| N:area:m0060 | place | シャンシャンシティ | シャンシャンシティ | Shanshanshiti | Shanshan City | — | — |  | m* area records | 2026-11-23 |
| N:area:m0061 | place | シャンシャンシティ | シャンシャンシティ | Shanshanshiti | Shanshan City | — | — |  | m* area records | 2026-11-23 |
| N:area:m0062 | place | 品川ホテル | しながわ ホテル | Shinagawa Hoteru | Shinagawa Hotel | — | — |  | m* area records | 2026-11-23 |
| N:area:m0063 | place | 品川ホテル | しながわ ホテル | Shinagawa Hoteru | Shinagawa Hotel | — | — |  | m* area records | 2026-11-23 |
| N:area:m0064 | place | 御花屋敷 | おはなやしき | Ohanayashiki | Ohana Yashiki | — | — |  | m* area records | 2026-11-23 |
| N:area:m0065 | place | 御花屋敷 | おはなやしき | Ohanayashiki | Ohana Yashiki | — | — |  | m* area records | 2026-11-23 |
| N:area:m0066 | place | 御茶ﾉ水ｼｪﾙﾀｰ | おちゃのみず シェルター | Ochanomizu Sherutā | Ochanomizu Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0067 | place | 御茶ﾉ水ｼｪﾙﾀｰ | おちゃのみず シェルター | Ochanomizu Sherutā | Ochanomizu Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0068 | place | ミレニアム　総本山 | ミレニアム そうほんざん | Mireniamu Sōhonzan | Millennium Head Temple | — | — | short form "Millennium Temple" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m0080 | place | MURAKAMI | MURAKAMI | MURAKAMI | MURAKAMI | — | — | debug area, named after a staff member; left as is | m* area records | 2026-11-23 |
| N:area:m0081 | place | 会話チェック | かいわチェック | Kaiwachekku | Talk Check | — | — | debug area | m* area records | 2026-11-23 |
| N:area:m0082 | place | 初台ｼｪﾙﾀｰ | はつだい シェルター | Hatsudai Sherutā | Hatsudai Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m0083 | place | ﾚｼﾞｽﾀﾝｽ基地 | レジスタンス きち | Rejisutansu Kichi | Resistance Base | — | — |  | m* area records | 2026-11-23 |
| N:area:m0084 | place | 労働キャンプ新宿 | ろうどうキャンプ しんじゅく | Rōdōkyanpu Shinjuku | Shinjuku Labor Camp | — | — |  | m* area records | 2026-11-23 |
| N:area:m0085 | place | 新宿都庁 | しんじゅく とちょう | Shinjuku Tochō | Shinjuku Tocho | — | — |  | m* area records | 2026-11-23 |
| N:area:m0086 | place | 亜空間 | あくうかん | Akūkan | Subspace | — | — |  | m* area records | 2026-11-23 |
| N:area:m0087 | place | 平沢研究所 | ひらさわ けんきゅうじょ | Hirasawa Kenkyūjo | Hirasawa Laboratory | — | — | reading of 平沢 unverified | m* area records | 2026-11-23 |
| N:area:m0088 | place | 新宿爆心地 | しんじゅく ばくしんち | Shinjuku Bakushinchi | Shinjuku Ground Zero | — | — |  | m* area records | 2026-11-23 |
| N:area:m0089 | place | 鬼子母神 | きしもじん | Kishimojin | Kishimojin | — | — | the temple of Kishimojin (Hariti) in Zoshigaya | m* area records | 2026-11-23 |
| N:area:m008a | place | 御茶ﾉ水ｼｪﾙﾀｰ | おちゃのみず シェルター | Ochanomizu Sherutā | Ochanomizu Shelter | — | — |  | m* area records | 2026-11-23 |
| N:area:m008b | place | 地下研究所 | ちか けんきゅうじょ | Chika Kenkyūjo | Underground Laboratory | — | — | short form "Underground Lab" for the 20-cell location caption | m* area records | 2026-11-23 |
| N:area:m00ff | place | ２Ｄ戦闘フィールド | ２Ｄ せんとう フィールド | ２Ｄ Sentō Fīrudo | 2D Battle Field | — | — | internal | m* area records | 2026-11-23 |

## Map cell labels

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:cell-label:0 | place | ターミナル | ターミナル | Tāminaru | Terminal | — | — | Atlus | et0101 cell labels | 2026-11-23 |
| N:cell-label:1 | place | 出口 | でぐち | Deguchi | Exit | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:2 | place | 昇り階段 | のぼりかいだん | Noborikaidan | Stairs Up | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:3 | place | 降り階段 | おりかいだん | Orikaidan | Stairs Down | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:4 | place | エレベータ | エレベータ | Erebēta | Elevator | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:5 | place | エレベータ | エレベータ | Erebēta | Elevator | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:6 | place | エレベータ | エレベータ | Erebēta | Elevator | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:7 | place | シュータ | シュータ | Shūta | Chute | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:16 | place | コンピュータショップ | コンピュータショップ | Konpyūtashoppu | Computer Shop | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:17 | place | 武器屋 | ぶきや | Bukiya | Weapon Shop | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:18 | place | 転送装置 | てんそうそうち | Tensōsōchi | Transfer Device | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:19 | place | 薬屋 | くすりや | Kusuriya | Pharmacy | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:20 | place | 邪教の館 | じゃきょうのやかた | Jakyōnoyakata | Cathedral of Shadows | — | — | Atlus | et0101 cell labels | 2026-11-23 |
| N:cell-label:21 | place | 病院 | びょういん | Byōin | Hospital | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:22 | place | 泉 | いずみ | Izumi | Spring | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:23 | place | 回復ポイント | かいふくポイント | Kaifukupointo | Recovery Point | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:24 | place | 防具屋 | ぼうぐや | Bōguya | Armor Shop | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:25 | place | 酒場 | さかば | Sakaba | Bar | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:26 | place | ラグの店 | ラグのみせ | Ragunomise | Rag's Shop | — | — | Atlus (the SMT I gem shop) | et0101 cell labels | 2026-11-23 |
| N:cell-label:27 | place | 道具屋 | どうぐや | Dōguya | Item Shop | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:59 | place | コンピュータ端末 | コンピュータたんまつ | Konpyūtatanmatsu | Computer Terminal | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:61 | place | 降り階段 | おりかいだん | Orikaidan | Stairs Down | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:69 | place | 泉 | いずみ | Izumi | Spring | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:70 | place | 泉 | いずみ | Izumi | Spring | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:71 | place | 泉 | いずみ | Izumi | Spring | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:80 | place | 昇り階段 | のぼりかいだん | Noborikaidan | Stairs Up | — | — |  | et0101 cell labels | 2026-11-23 |
| N:cell-label:81 | place | 降り階段 | おりかいだん | Orikaidan | Stairs Down | — | — |  | et0101 cell labels | 2026-11-23 |

## World-map districts

| ID | Kind | Japanese | Reading | Hepburn | English | Honorific use / address | Speech style | Notes and reasoning | First seen | Decided |
|---|---|---|---|---|---|---|---|---|---|---|
| N:place:0 | place | (blank) | — | — | (blank) | — | — | blank in the data | et000d place table | 2026-11-23 |
| N:place:1 | place | 長崎 | ながさき | Nagasaki | Nagasaki | — | — |  | et000d place table | 2026-11-23 |
| N:place:2 | place | 南長崎 | みなみながさき | Minami-Nagasaki | Minami-Nagasaki | — | — |  | et000d place table | 2026-11-23 |
| N:place:3 | place | 東中野 | ひがしなかの | Higashi-Nakano | Higashi-Nakano | — | — |  | et000d place table | 2026-11-23 |
| N:place:4 | place | 池袋 | いけぶくろ | Ikebukuro | Ikebukuro | — | — |  | et000d place table | 2026-11-23 |
| N:place:5 | place | 西池袋 | にしいけぶくろ | Nishi-Ikebukuro | Nishi-Ikebukuro | — | — |  | et000d place table | 2026-11-23 |
| N:place:6 | place | 東池袋 | ひがしいけぶくろ | Higashi-Ikebukuro | Higashi-Ikebukuro | — | — |  | et000d place table | 2026-11-23 |
| N:place:7 | place | 南池袋 | みなみいけぶくろ | Minami-Ikebukuro | Minami-Ikebukuro | — | — |  | et000d place table | 2026-11-23 |
| N:place:8 | place | 目白 | めじろ | Mejiro | Mejiro | — | — |  | et000d place table | 2026-11-23 |
| N:place:9 | place | 目白台 | めじろだい | Mejirodai | Mejirodai | — | — |  | et000d place table | 2026-11-23 |
| N:place:10 | place | 上落合 | かみおちあい | Kami-Ochiai | Kami-Ochiai | — | — |  | et000d place table | 2026-11-23 |
| N:place:11 | place | 中落合 | なかおちあい | Naka-Ochiai | Naka-Ochiai | — | — |  | et000d place table | 2026-11-23 |
| N:place:12 | place | 下落合 | しもおちあい | Shimo-Ochiai | Shimo-Ochiai | — | — |  | et000d place table | 2026-11-23 |
| N:place:13 | place | 雑司が谷 | ぞうしがや | Zōshigaya | Zoshigaya | — | — |  | et000d place table | 2026-11-23 |
| N:place:14 | place | 南大塚 | みなみおおつか | Minami-Ōtsuka | Minami-Otsuka | — | — |  | et000d place table | 2026-11-23 |
| N:place:15 | place | 大塚 | おおつか | Ōtsuka | Otsuka | — | — |  | et000d place table | 2026-11-23 |
| N:place:16 | place | 千石 | せんごく | Sengoku | Sengoku | — | — |  | et000d place table | 2026-11-23 |
| N:place:17 | place | 小石川 | こいしかわ | Koishikawa | Koishikawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:18 | place | 本駒込 | ほんこまごめ | Hon-Komagome | Hon-Komagome | — | — |  | et000d place table | 2026-11-23 |
| N:place:19 | place | 千駄木 | せんだぎ | Sendagi | Sendagi | — | — |  | et000d place table | 2026-11-23 |
| N:place:20 | place | 谷中 | やなか | Yanaka | Yanaka | — | — |  | et000d place table | 2026-11-23 |
| N:place:21 | place | 白山 | はくさん | Hakusan | Hakusan | — | — |  | et000d place table | 2026-11-23 |
| N:place:22 | place | 西日暮里 | にしにっぽり | Nishi-Nippori | Nishi-Nippori | — | — |  | et000d place table | 2026-11-23 |
| N:place:23 | place | 東日暮里 | ひがしにっぽり | Higashi-Nippori | Higashi-Nippori | — | — |  | et000d place table | 2026-11-23 |
| N:place:24 | place | 下谷 | したや | Shitaya | Shitaya | — | — |  | et000d place table | 2026-11-23 |
| N:place:25 | place | 南千住 | みなみせんじゅ | Minami-Senju | Minami-Senju | — | — |  | et000d place table | 2026-11-23 |
| N:place:26 | place | 三ノ輪 | みのわ | Minowa | Minowa | — | — |  | et000d place table | 2026-11-23 |
| N:place:27 | place | 日本是 | にほんづつみ | Nihonzutsumi | Nihonzutsumi | — | — | the data has 日本是, a slip for 日本堤 (it lies between Minowa and Kiyokawa); corrected, logged in the parity manifest | et000d place table | 2026-11-23 |
| N:place:28 | place | 清川 | きよかわ | Kiyokawa | Kiyokawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:29 | place | 竜泉 | りゅうせん | Ryūsen | Ryusen | — | — |  | et000d place table | 2026-11-23 |
| N:place:30 | place | 浅草 | あさくさ | Asakusa | Asakusa | — | — |  | et000d place table | 2026-11-23 |
| N:place:31 | place | 元浅草 | もとあさくさ | Moto-Asakusa | Moto-Asakusa | — | — |  | et000d place table | 2026-11-23 |
| N:place:32 | place | 西浅草 | にしあさくさ | Nishi-Asakusa | Nishi-Asakusa | — | — |  | et000d place table | 2026-11-23 |
| N:place:33 | place | 浅草橋 | あさくさばし | Asakusabashi | Asakusabashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:34 | place | 高田馬場 | たかだのばば | Takadanobaba | Takadanobaba | — | — |  | et000d place table | 2026-11-23 |
| N:place:35 | place | 高田 | たかだ | Takada | Takada | — | — |  | et000d place table | 2026-11-23 |
| N:place:36 | place | 早稲田 | わせだ | Waseda | Waseda | — | — |  | et000d place table | 2026-11-23 |
| N:place:37 | place | 小日向 | こひなた | Kohinata | Kohinata | — | — |  | et000d place table | 2026-11-23 |
| N:place:38 | place | 関口 | せきぐち | Sekiguchi | Sekiguchi | — | — |  | et000d place table | 2026-11-23 |
| N:place:39 | place | 山吹 | やまぶき | Yamabuki | Yamabuki | — | — |  | et000d place table | 2026-11-23 |
| N:place:40 | place | 水道 | すいどう | Suidō | Suido | — | — |  | et000d place table | 2026-11-23 |
| N:place:41 | place | 本郷 | ほんごう | Hongō | Hongo | — | — |  | et000d place table | 2026-11-23 |
| N:place:42 | place | 上野 | うえの | Ueno | Ueno | — | — |  | et000d place table | 2026-11-23 |
| N:place:43 | place | 東上野 | ひがしうえの | Higashi-Ueno | Higashi-Ueno | — | — |  | et000d place table | 2026-11-23 |
| N:place:44 | place | 北野 | きたの | Kitano | Kitano | — | — | provisional. No such district in Taito; perhaps 北上野 (Kita-Ueno). Kept as written | et000d place table | 2026-11-23 |
| N:place:45 | place | 松ヶ谷 | まつがや | Matsugaya | Matsugaya | — | — | written 松ヶ谷 in the data (today 松が谷) | et000d place table | 2026-11-23 |
| N:place:46 | place | 池ノ端 | いけのはた | Ikenohata | Ikenohata | — | — | written 池ノ端 in the data (today 池之端) | et000d place table | 2026-11-23 |
| N:place:47 | place | 湯島 | ゆしま | Yushima | Yushima | — | — |  | et000d place table | 2026-11-23 |
| N:place:48 | place | 入谷 | いりや | Iriya | Iriya | — | — |  | et000d place table | 2026-11-23 |
| N:place:49 | place | 花川戸 | はなかわど | Hanakawado | Hanakawado | — | — |  | et000d place table | 2026-11-23 |
| N:place:50 | place | 本所 | ほんじょ | Honjo | Honjo | — | — |  | et000d place table | 2026-11-23 |
| N:place:51 | place | 雷門 | かみなりもん | Kaminarimon | Kaminarimon | — | — |  | et000d place table | 2026-11-23 |
| N:place:52 | place | 新宿 | しんじゅく | Shinjuku | Shinjuku | — | — |  | et000d place table | 2026-11-23 |
| N:place:53 | place | 北新宿 | きたしんじゅく | Kita-Shinjuku | Kita-Shinjuku | — | — |  | et000d place table | 2026-11-23 |
| N:place:54 | place | 西新宿 | にししんじゅく | Nishi-Shinjuku | Nishi-Shinjuku | — | — |  | et000d place table | 2026-11-23 |
| N:place:55 | place | 百人町 | ひゃくにんちょう | Hyakuninchō | Hyakunincho | — | — |  | et000d place table | 2026-11-23 |
| N:place:56 | place | 大久保 | おおくぼ | Ōkubo | Okubo | — | — |  | et000d place table | 2026-11-23 |
| N:place:57 | place | 中央 | ちゅうおう | Chūō | Chuo | — | — |  | et000d place table | 2026-11-23 |
| N:place:58 | place | 歌舞伎町 | かぶきちょう | Kabukichō | Kabukicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:59 | place | 戸山 | とやま | Toyama | Toyama | — | — |  | et000d place table | 2026-11-23 |
| N:place:60 | place | 原町 | はらまち | Haramachi | Haramachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:61 | place | 若松町 | わかまつちょう | Wakamatsuchō | Wakamatsucho | — | — |  | et000d place table | 2026-11-23 |
| N:place:62 | place | 市ヶ谷 | いちがや | Ichigaya | Ichigaya | — | — |  | et000d place table | 2026-11-23 |
| N:place:63 | place | 余丁町 | よちょうまち | Yochōmachi | Yochomachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:64 | place | 矢吹 | やぶき | Yabuki | Yabuki | — | — | provisional. No such district in Shinjuku; kept as written | et000d place table | 2026-11-23 |
| N:place:65 | place | 東五軒 | ひがしごけん | Higashi-Goken | Higashi-Goken | — | — |  | et000d place table | 2026-11-23 |
| N:place:66 | place | 新小川町 | しんおがわまち | Shin-Ogawamachi | Shin-Ogawamachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:67 | place | 弁天町 | べんてんちょう | Bentenchō | Bentencho | — | — |  | et000d place table | 2026-11-23 |
| N:place:68 | place | 榎町 | えのきちょう | Enokichō | Enokicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:69 | place | 矢入町 | やいりちょう | Yairichō | Yairicho | — | — | provisional. Probably 矢来町 (Yaraicho), which lies between Enokicho and Kagurazaka; kept as written until the owner decides | et000d place table | 2026-11-23 |
| N:place:70 | place | 神楽坂 | かぐらざか | Kagurazaka | Kagurazaka | — | — |  | et000d place table | 2026-11-23 |
| N:place:71 | place | 飯田橋 | いいだばし | Iidabashi | Iidabashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:72 | place | 富士見町 | ふじみちょう | Fujimichō | Fujimicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:73 | place | 神田 | かんだ | Kanda | Kanda | — | — |  | et000d place table | 2026-11-23 |
| N:place:74 | place | 外神田 | そとかんだ | Soto-Kanda | Soto-Kanda | — | — |  | et000d place table | 2026-11-23 |
| N:place:75 | place | 九段 | くだん | Kudan | Kudan | — | — |  | et000d place table | 2026-11-23 |
| N:place:76 | place | 九段北 | くだんきた | Kudan-Kita | Kudan-Kita | — | — |  | et000d place table | 2026-11-23 |
| N:place:77 | place | 九段南 | くだんみなみ | Kudan-Minami | Kudan-Minami | — | — |  | et000d place table | 2026-11-23 |
| N:place:78 | place | 台東 | たいとう | Taitō | Taito | — | — |  | et000d place table | 2026-11-23 |
| N:place:79 | place | 東駒形 | ひがしこまがた | Higashi-Komagata | Higashi-Komagata | — | — |  | et000d place table | 2026-11-23 |
| N:place:80 | place | 三筋 | みすじ | Misuji | Misuji | — | — |  | et000d place table | 2026-11-23 |
| N:place:81 | place | 蔵前 | くらまえ | Kuramae | Kuramae | — | — |  | et000d place table | 2026-11-23 |
| N:place:82 | place | 亀沢 | かめざわ | Kamezawa | Kamezawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:83 | place | 本町 | ほんまち | Honmachi | Honmachi | — | — | provisional. Taken as Honmachi in Shibuya, next to Hatsudai; reading unverified | et000d place table | 2026-11-23 |
| N:place:84 | place | 千駄ヶ谷 | せんだがや | Sendagaya | Sendagaya | — | — |  | et000d place table | 2026-11-23 |
| N:place:85 | place | 代々木 | よよぎ | Yoyogi | Yoyogi | — | — |  | et000d place table | 2026-11-23 |
| N:place:86 | place | 元代々木 | もとよよぎ | Moto-Yoyogi | Moto-Yoyogi | — | — |  | et000d place table | 2026-11-23 |
| N:place:87 | place | 富久町 | とみひさちょう | Tomihisachō | Tomihisacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:88 | place | 住吉町 | すみよしちょう | Sumiyoshichō | Sumiyoshicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:89 | place | 四谷 | よつや | Yotsuya | Yotsuya | — | — |  | et000d place table | 2026-11-23 |
| N:place:90 | place | 愛住町 | あいずみちょう | Aizumichō | Aizumicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:91 | place | 荒木町 | あらきちょう | Arakichō | Arakicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:92 | place | 大京町 | だいきょうちょう | Daikyōchō | Daikyocho | — | — |  | et000d place table | 2026-11-23 |
| N:place:93 | place | 左門町 | さもんちょう | Samonchō | Samoncho | — | — |  | et000d place table | 2026-11-23 |
| N:place:94 | place | 一番町 | いちばんちょう | Ichibanchō | Ichibancho | — | — |  | et000d place table | 2026-11-23 |
| N:place:95 | place | 二番町 | にばんちょう | Nibanchō | Nibancho | — | — |  | et000d place table | 2026-11-23 |
| N:place:96 | place | 三番町 | さんばんちょう | Sanbanchō | Sanbancho | — | — |  | et000d place table | 2026-11-23 |
| N:place:97 | place | 四番町 | よんばんちょう | Yonbanchō | Yonbancho | — | — |  | et000d place table | 2026-11-23 |
| N:place:98 | place | 五番町 | ごばんちょう | Gobanchō | Gobancho | — | — |  | et000d place table | 2026-11-23 |
| N:place:99 | place | 三栄町 | さんえいちょう | San'eichō | San'eicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:100 | place | 本塩町 | ほんしおちょう | Honshiochō | Honshiocho | — | — |  | et000d place table | 2026-11-23 |
| N:place:101 | place | 若葉町 | わかばちょう | Wakabachō | Wakabacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:102 | place | 大手町 | おおてまち | Ōtemachi | Otemachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:103 | place | 日本橋 | にほんばし | Nihonbashi | Nihonbashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:104 | place | 柳橋 | やなぎばし | Yanagibashi | Yanagibashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:105 | place | 横綱 | よこあみ | Yokoami | Yokoami | — | — | the data has 横綱 (yokozuna), the well-known slip for 横網 beside Ryogoku; corrected, logged in the parity manifest | et000d place table | 2026-11-23 |
| N:place:106 | place | 東日本橋 | ひがしにほんばし | Higashi-Nihonbashi | Higashi-Nihonbashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:107 | place | 両国橋 | りょうごくばし | Ryōgokubashi | Ryogokubashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:108 | place | 両国 | りょうごく | Ryōgoku | Ryogoku | — | — |  | et000d place table | 2026-11-23 |
| N:place:109 | place | 緑町 | みどりちょう | Midorichō | Midoricho | — | — |  | et000d place table | 2026-11-23 |
| N:place:110 | place | 千歳 | ちとせ | Chitose | Chitose | — | — |  | et000d place table | 2026-11-23 |
| N:place:111 | place | 立川 | たてかわ | Tatekawa | Tatekawa | — | — | 立川 in Sumida is Tatekawa, not Tachikawa | et000d place table | 2026-11-23 |
| N:place:112 | place | 新大橋 | しんおおはし | Shin-Ōhashi | Shin-Ohashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:113 | place | 森下 | もりした | Morishita | Morishita | — | — |  | et000d place table | 2026-11-23 |
| N:place:114 | place | 銀座 | ぎんざ | Ginza | Ginza | — | — |  | et000d place table | 2026-11-23 |
| N:place:115 | place | 初台 | はつだい | Hatsudai | Hatsudai | — | — |  | et000d place table | 2026-11-23 |
| N:place:116 | place | 明治神宮 | めいじ じんぐう | Meiji Jingū | Meiji Jingu | — | — | the shrine and its grounds | et000d place table | 2026-11-23 |
| N:place:117 | place | 西原 | にしはら | Nishihara | Nishihara | — | — |  | et000d place table | 2026-11-23 |
| N:place:118 | place | 信濃町 | しなのまち | Shinanomachi | Shinanomachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:119 | place | 霞岳町 | かすみがおかまち | Kasumigaokamachi | Kasumigaokamachi | — | — | written 霞岳町, the old form of 霞ヶ丘町 | et000d place table | 2026-11-23 |
| N:place:120 | place | 赤坂 | あかさか | Akasaka | Akasaka | — | — |  | et000d place table | 2026-11-23 |
| N:place:121 | place | 元赤坂 | もとあかさか | Moto-Akasaka | Moto-Akasaka | — | — |  | et000d place table | 2026-11-23 |
| N:place:122 | place | 神宮前 | じんぐうまえ | Jingūmae | Jingumae | — | — |  | et000d place table | 2026-11-23 |
| N:place:123 | place | 北青山 | きたあおやま | Kita-Aoyama | Kita-Aoyama | — | — |  | et000d place table | 2026-11-23 |
| N:place:124 | place | 南青山 | みなみあおやま | Minami-Aoyama | Minami-Aoyama | — | — |  | et000d place table | 2026-11-23 |
| N:place:125 | place | 青山霊園 | あおやま れいえん | Aoyama Reien | Aoyama Cemetery | — | — |  | et000d place table | 2026-11-23 |
| N:place:126 | place | 小島 | こじま | Kojima | Kojima | — | — |  | et000d place table | 2026-11-23 |
| N:place:127 | place | 麹町 | こうじまち | Kōjimachi | Kojimachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:128 | place | 若葉 | わかば | Wakaba | Wakaba | — | — |  | et000d place table | 2026-11-23 |
| N:place:129 | place | 紀尾井町 | きおいちょう | Kioichō | Kioicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:130 | place | 平河町 | ひらかわちょう | Hirakawachō | Hirakawacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:131 | place | 隼町 | はやぶさちょう | Hayabusachō | Hayabusacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:132 | place | 永田町 | ながたちょう | Nagatachō | Nagatacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:133 | place | 南元町 | みなみもとまち | Minami-Motomachi | Minami-Motomachi | — | — |  | et000d place table | 2026-11-23 |
| N:place:134 | place | 秋葉原 | あきはばら | Akihabara | Akihabara | — | — |  | et000d place table | 2026-11-23 |
| N:place:135 | place | 皇居外苑 | こうきょ がいえん | Kōkyo Gaien | Kokyo Gaien | — | — | the outer garden of the Imperial Palace | et000d place table | 2026-11-23 |
| N:place:136 | place | 丸の内 | まるのうち | Marunōchi | Marunochi | — | — |  | et000d place table | 2026-11-23 |
| N:place:137 | place | 霞が関 | かすみがせき | Kasumigaseki | Kasumigaseki | — | — |  | et000d place table | 2026-11-23 |
| N:place:138 | place | 日比谷 | ひびや | Hibiya | Hibiya | — | — |  | et000d place table | 2026-11-23 |
| N:place:139 | place | 有楽町 | ゆうらくちょう | Yūrakuchō | Yurakucho | — | — |  | et000d place table | 2026-11-23 |
| N:place:140 | place | 兜町 | かぶとちょう | Kabutochō | Kabutocho | — | — |  | et000d place table | 2026-11-23 |
| N:place:141 | place | 箱崎 | はこざき | Hakozaki | Hakozaki | — | — |  | et000d place table | 2026-11-23 |
| N:place:142 | place | 八重洲 | やえす | Yaesu | Yaesu | — | — |  | et000d place table | 2026-11-23 |
| N:place:143 | place | 茅場町 | かやばちょう | Kayabachō | Kayabacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:144 | place | 京橋 | きょうばし | Kyōbashi | Kyobashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:145 | place | 八丁堀 | はっちょうぼり | Hatchōbori | Hatchobori | — | — |  | et000d place table | 2026-11-23 |
| N:place:146 | place | 新川 | しんかわ | Shinkawa | Shinkawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:147 | place | 蠣殻町 | かきがらちょう | Kakigarachō | Kakigaracho | — | — |  | et000d place table | 2026-11-23 |
| N:place:148 | place | 清澄 | きよすみ | Kiyosumi | Kiyosumi | — | — |  | et000d place table | 2026-11-23 |
| N:place:149 | place | 白河 | しらかわ | Shirakawa | Shirakawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:150 | place | 三好 | みよし | Miyoshi | Miyoshi | — | — |  | et000d place table | 2026-11-23 |
| N:place:151 | place | 福住 | ふくずみ | Fukuzumi | Fukuzumi | — | — |  | et000d place table | 2026-11-23 |
| N:place:152 | place | 深川 | ふかがわ | Fukagawa | Fukagawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:153 | place | 木端 | きば | Kiba | Kiba | — | — | the data has 木端, a slip for 木場 beside Fukagawa and Fuyuki; corrected, logged in the parity manifest | et000d place table | 2026-11-23 |
| N:place:154 | place | 上原 | うえはら | Uehara | Uehara | — | — |  | et000d place table | 2026-11-23 |
| N:place:155 | place | 富ヶ谷 | とみがや | Tomigaya | Tomigaya | — | — |  | et000d place table | 2026-11-23 |
| N:place:156 | place | 神南 | じんなん | Jinnan | Jinnan | — | — |  | et000d place table | 2026-11-23 |
| N:place:157 | place | 内幸町 | うちさいわいちょう | Uchisaiwaichō | Uchisaiwaicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:158 | place | 虎ノ門 | とらのもん | Toranomon | Toranomon | — | — |  | et000d place table | 2026-11-23 |
| N:place:159 | place | 新橋 | しんばし | Shinbashi | Shinbashi | — | — | ん is always n (style guide); signage has Shimbashi | et000d place table | 2026-11-23 |
| N:place:160 | place | 西新橋 | にししんばし | Nishi-Shinbashi | Nishi-Shinbashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:161 | place | 東新橋 | ひがししんばし | Higashi-Shinbashi | Higashi-Shinbashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:162 | place | 築地 | つきじ | Tsukiji | Tsukiji | — | — |  | et000d place table | 2026-11-23 |
| N:place:163 | place | 愛宕 | あたご | Atago | Atago | — | — |  | et000d place table | 2026-11-23 |
| N:place:164 | place | 新富町 | しんとみちょう | Shintomichō | Shintomicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:165 | place | 明石町 | あかしちょう | Akashichō | Akashicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:166 | place | 月島 | つきしま | Tsukishima | Tsukishima | — | — |  | et000d place table | 2026-11-23 |
| N:place:167 | place | 門前仲町 | もんぜんなかちょう | Monzen-Nakachō | Monzen-Nakacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:168 | place | 冬木 | ふゆき | Fuyuki | Fuyuki | — | — |  | et000d place table | 2026-11-23 |
| N:place:169 | place | 越中島 | えっちゅうじま | Etchūjima | Etchujima | — | — |  | et000d place table | 2026-11-23 |
| N:place:170 | place | 富岡 | とみおか | Tomioka | Tomioka | — | — |  | et000d place table | 2026-11-23 |
| N:place:171 | place | 古石場 | ふるいしば | Furuishiba | Furuishiba | — | — |  | et000d place table | 2026-11-23 |
| N:place:172 | place | 塩浜 | しおはま | Shiohama | Shiohama | — | — |  | et000d place table | 2026-11-23 |
| N:place:173 | place | 駒場 | こまば | Komaba | Komaba | — | — |  | et000d place table | 2026-11-23 |
| N:place:174 | place | 松涛 | しょうとう | Shōtō | Shoto | — | — |  | et000d place table | 2026-11-23 |
| N:place:175 | place | 宇田川 | うだがわ | Udagawa | Udagawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:176 | place | 渋谷 | しぶや | Shibuya | Shibuya | — | — |  | et000d place table | 2026-11-23 |
| N:place:177 | place | 道玄坂 | どうげんざか | Dōgenzaka | Dogenzaka | — | — |  | et000d place table | 2026-11-23 |
| N:place:178 | place | 神泉 | しんせん | Shinsen | Shinsen | — | — |  | et000d place table | 2026-11-23 |
| N:place:179 | place | 桜丘町 | さくらがおかちょう | Sakuragaokachō | Sakuragaokacho | — | — |  | et000d place table | 2026-11-23 |
| N:place:180 | place | 大橋 | おおはし | Ōhashi | Ohashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:181 | place | 青葉台 | あおばだい | Aobadai | Aobadai | — | — |  | et000d place table | 2026-11-23 |
| N:place:182 | place | 南平台町 | なんぺいだいちょう | Nanpeidaichō | Nanpeidaicho | — | — |  | et000d place table | 2026-11-23 |
| N:place:183 | place | 西麻布 | にしあざぶ | Nishi-Azabu | Nishi-Azabu | — | — |  | et000d place table | 2026-11-23 |
| N:place:184 | place | 元麻布 | もとあざぶ | Moto-Azabu | Moto-Azabu | — | — |  | et000d place table | 2026-11-23 |
| N:place:185 | place | 麻布台 | あざぶだい | Azabudai | Azabudai | — | — |  | et000d place table | 2026-11-23 |
| N:place:186 | place | 麻布十番 | あざぶじゅうばん | Azabu-Jūban | Azabu-Juban | — | — |  | et000d place table | 2026-11-23 |
| N:place:187 | place | 南麻布 | みなみあざぶ | Minami-Azabu | Minami-Azabu | — | — |  | et000d place table | 2026-11-23 |
| N:place:188 | place | 東 | ひがし | Higashi | Higashi | — | — |  | et000d place table | 2026-11-23 |
| N:place:189 | place | 広尾 | ひろお | Hiroo | Hiroo | — | — |  | et000d place table | 2026-11-23 |
| N:place:190 | place | 六本木 | ろっぽんぎ | Roppongi | Roppongi | — | — |  | et000d place table | 2026-11-23 |
| N:place:191 | place | 芝公園 | しばこうえん | Shiba-Kōen | Shiba-Koen | — | — |  | et000d place table | 2026-11-23 |
| N:place:192 | place | 芝大門 | しばだいもん | Shiba-Daimon | Shiba-Daimon | — | — |  | et000d place table | 2026-11-23 |
| N:place:193 | place | 芝 | しば | Shiba | Shiba | — | — |  | et000d place table | 2026-11-23 |
| N:place:194 | place | 芝浦 | しばうら | Shibaura | Shibaura | — | — |  | et000d place table | 2026-11-23 |
| N:place:195 | place | 三田 | みた | Mita | Mita | — | — |  | et000d place table | 2026-11-23 |
| N:place:196 | place | 勝どき | かちどき | Kachidoki | Kachidoki | — | — |  | et000d place table | 2026-11-23 |
| N:place:197 | place | 晴海 | はるみ | Harumi | Harumi | — | — |  | et000d place table | 2026-11-23 |
| N:place:198 | place | 豊洲 | とよす | Toyosu | Toyosu | — | — |  | et000d place table | 2026-11-23 |
| N:place:199 | place | 東山 | ひがしやま | Higashiyama | Higashiyama | — | — |  | et000d place table | 2026-11-23 |
| N:place:200 | place | 猿楽町 | さるがくちょう | Sarugakuchō | Sarugakucho | — | — |  | et000d place table | 2026-11-23 |
| N:place:201 | place | 祐天寺 | ゆうてんじ | Yūtenji | Yutenji | — | — |  | et000d place table | 2026-11-23 |
| N:place:202 | place | 目黒 | めぐろ | Meguro | Meguro | — | — |  | et000d place table | 2026-11-23 |
| N:place:203 | place | 上目黒 | かみめぐろ | Kami-Meguro | Kami-Meguro | — | — |  | et000d place table | 2026-11-23 |
| N:place:204 | place | 中目黒 | なかめぐろ | Naka-Meguro | Naka-Meguro | — | — |  | et000d place table | 2026-11-23 |
| N:place:205 | place | 下目黒 | しもめぐろ | Shimo-Meguro | Shimo-Meguro | — | — |  | et000d place table | 2026-11-23 |
| N:place:206 | place | 恵比寿 | えびす | Ebisu | Ebisu | — | — |  | et000d place table | 2026-11-23 |
| N:place:207 | place | 白金 | しろかね | Shirokane | Shirokane | — | — |  | et000d place table | 2026-11-23 |
| N:place:208 | place | 白金台 | しろかねだい | Shirokanedai | Shirokanedai | — | — |  | et000d place table | 2026-11-23 |
| N:place:209 | place | 高輪 | たかなわ | Takanawa | Takanawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:210 | place | 海岸 | かいがん | Kaigan | Kaigan | — | — |  | et000d place table | 2026-11-23 |
| N:place:211 | place | 東雲 | しののめ | Shinonome | Shinonome | — | — |  | et000d place table | 2026-11-23 |
| N:place:212 | place | 有明 | ありあけ | Ariake | Ariake | — | — |  | et000d place table | 2026-11-23 |
| N:place:213 | place | 上大崎 | かみおおさき | Kami-Ōsaki | Kami-Osaki | — | — |  | et000d place table | 2026-11-23 |
| N:place:214 | place | 東五反田 | ひがしごたんだ | Higashi-Gotanda | Higashi-Gotanda | — | — |  | et000d place table | 2026-11-23 |
| N:place:215 | place | 港南 | こうなん | Kōnan | Konan | — | — |  | et000d place table | 2026-11-23 |
| N:place:216 | place | 北品川 | きたしながわ | Kita-Shinagawa | Kita-Shinagawa | — | — |  | et000d place table | 2026-11-23 |
| N:place:217 | place | 代々木公園 | よよぎ こうえん | Yoyogi Kōen | Yoyogi Park | — | — |  | et000d place table | 2026-11-23 |
| N:place:218 | place | 新宿爆心地 | しんじゅく ばくしんち | Shinjuku Bakushinchi | Shinjuku Ground Zero | — | — |  | et000d place table | 2026-11-23 |
| N:place:219 | place | 北の丸公園 | きたのまる こうえん | Kitanomaru Kōen | Kitanomaru Park | — | — |  | et000d place table | 2026-11-23 |
| N:place:220 | place | 日比谷公園 | ひびや こうえん | Hibiya Kōen | Hibiya Park | — | — |  | et000d place table | 2026-11-23 |

## Change log
One row per change to a decided name. Newest first.

| Date | ID | Old English | New English | Why | Uses fixed |
|---|---|---|---|---|---|
| 2026-11-30 | N:demon-class:10; N:human-title:2, 3, 5 | the flags `fit: 11 > 10`, `8 > 6`, `10 > 6`, `7 > 6` | no flag: the names are unchanged | the flags measured against the longest Japanese name; the status page has room (style guide 8: classes and titles) | none |
| 2026-11-26 | N:item:432, 450, 453, 463, 514, 597, 645, 646, 672, 703; N:skill:267, 300, 301, 307 | the short forms | none: the full names only | the English ROM prints item and skill names whole (code side D148); the short forms were no longer used | none |
| 2026-11-25 | T:magicstone | Magic Stone | magic stone | the owner: 魔石 is one item, Life Stone (N:item:34; a demon's offer menu grants item 34 through the reward table et0100). Demons call it a magic stone, lower case, in their own speech; the hero's menus say Life Stone | 26 menu rows to Life Stone, 22 demon rows to magic stone (ms6000 to ms6016, ms6106 to ms6109, id0099 to id014e) |
| 2026-11-25 | the 46 rows of 2026-11-24 below, and N:skill:267, 300, 301, 307 | the short forms | the full names again in English; the short forms kept as "short form" in the notes and in the `fit` column of `en/names.tsv` | the decomp is in hand, so the code side can widen columns and show the full names; the game shows the short form only where a column stays narrow | skill description 307 says Holy King's Sword again |
| 2026-11-24 | N:area: m0017, m001c, m001e, m0022, m0026, m0027, m002c, m003b, m003c, m0040, m0045, m0047 | Otemachi, Ochanomizu, Shinbashi, Ueno, Asakusa, Kasumigaseki, Roppongi, Gokokuji, Iidabashi, Sendagi, Minowa, Akihabara Subway Station | the same names with Station alone | the location caption holds 20 cells (`ClearLocationCaption` in `InfoBar.h` clears 10 full-width spaces; the floor label starts at x=176). 地下鉄X駅 is "X Station" in the area table; dialogue keeps "X Subway Station". Ueno fitted but follows the others | none: dialogue keeps the long forms |
| 2026-11-24 | N:area: m003a, m003e, m0046, m0042, m001f, m0025 | Higashi-Ikebukuro Subway Station, Meiji-Jingumae Station, Shibaura Pier Station, Shinagawa Aquarium Station, Akihabara Station Building, Asakusa Subway Building | Higashi-Ikebukuro, Meiji-Jingumae Sta., Shibaura Pier Sta., Aquarium Station, Akihabara Sta. Bldg, Asakusa Subway Bldg | the 20-cell location caption; "Station" where it fits, "Sta." where not, nothing where even that does not fit | none |
| 2026-11-24 | N:area: m0003, m0006, m0019, m001a, m001b, m0011, m0018, m0068, m0020, m002d, m008b | Togo Shrine Underground, Shinjuku/Yaesu/Ginza/Kanda Underground Mall, Millennium Head Temple (three rows), Baal Cult Headquarters, Grand Pleasure Quarter, Underground Laboratory | Under Togo Shrine, Shinjuku/Yaesu/Ginza/Kanda Underground, Millennium Temple, Baal Cult HQ, Pleasure Quarter, Underground Lab | the 20-cell location caption; 地下街 is "X Underground" in the area table and "X Underground Mall" in dialogue | none |
| 2026-11-24 | N:item:432, 450, 453, 463, 514, 597, 645, 646, 672, 703 | Chemical Warfare Suit, Hidden Dragon Armor, Rising Dragon Armor, Yellow Emperor Armor, Gilgamesh's Helm, Gilgamesh's Armor, Gauntlets of Plenty, Gilgamesh's Gauntlets, Heavy Metal Horseshoes, Gilgamesh's Greaves | Anti-Chemical Suit, Crouching Dragon, Rising Dragon, Huangdi Armor, Gilgamesh Helm, Gilgamesh Armor, Harvest Gauntlets, Gilgamesh Gauntlet, Heavy Metal Shoes, Gilgamesh Greaves | the bag list prints item names with `%-18.18s` (`itemrecord.c`); 臥龍 now matches the skill Crouching Dragon (臥竜刹); the Gilgamesh set loses the possessive so that all four fit | none |
| 2026-11-24 | N:object:p2038, p20ee, p20ef, p20f0, p20f1, p20f6, p216d | Hatsuseo-no-Mikoto, Demon Student Akira/Hiroko/Yoshio/Miki, Mother-Child Fusion, Beelzebub's Thrall | Hatsuseo, Demon Kid Akira/Hiroko/Yoshio/Miki, Mother and Child, Beelzebub Thrall | the object name field holds 16 letters (`ObjectRecord` `name[17]`), and fusion and the status panel print `%-16.16s`. -no-Mikoto is dropped as Atlus drops it; dialogue keeps Hatsuseo-no-Mikoto | none |
| 2026-11-24 | CD:collapse, paralyze, possessed, suffocate, halluc, berserk, vampire | (no short form) | short forms KO, Paral., Poss., Suffo., Hallu., Bersk., Vamp. | the condition column is 6 cells (`%-6.6s` in `character.c`, a 7-cell grid in the status panel); the full names stay in descriptions and messages | `translation/en/code.tsv`, column `fit` |
| 2026-11-24 | N:item:700 | Card Boots | Trample Boots | トランプ is "tramp" here, not playing cards: the item's description calls them giant boots for stomping | none |
| 2026-11-24 | N:skill:267, N:skill:300, N:skill:301, N:skill:307 | Death Curse Arrow, White Dog's Tongue, Black Dog's Tongue, Holy King's Sword | Deathcurse Arrow, White Dog Tongue, Black Dog Tongue, Holy King Sword | the skill list prints names with `%-16.16s` (statuspanel.c), so a skill name over 16 bytes is cut | skill description 307 |
| 2026-11-23 | N:object:p2170 | Naas Fly | Nasu Fly | ナアス identified as Nasu, the Zoroastrian corpse demon that comes as a fly. Re-examined after the third clean-room reading (style guide, section 11); decided on the mythology, not on the other translation's wording | none |
| 2026-11-23 | N:skill:75, N:skill:76 | Desaman, Madesaman | Desummon, Madesummon | the game's own description says the spell makes a demon withdraw: デサマン is de + summon. Re-examined after the third reading | none |
| 2026-11-23 | N:skill:95 | Ilsio | Illusio | the description says it creates a phantom of the caster: Latin illusio. Re-examined after the third reading | none |
| 2026-11-23 | N:item:240 | Queen Bute | Queen's Whip | the description calls it a leather battle whip for women; ビュート is not an English word, so the name is translated by meaning. Re-examined after the third reading | none |
| 2026-11-23 | N:item:659 | Crow Blood | Blood Claw | the description calls it a bird's talon stained with blood: クロウ is claw, not crow. Re-examined after the third reading | none |
| 2026-11-23 | T:ddm | DDM | D.D.M. | the script writes Ｄ.Ｄ.Ｍ. with dots every time (15 uses) and spells it out once as Digital Devil Mail; the old row came from public sources and said it was never spelled out | none: no translated row used the old form |
| 2026-11-23 | (all) | — | first version | index created from the dump of 2026-11-23 (`def19bd`) | — |
