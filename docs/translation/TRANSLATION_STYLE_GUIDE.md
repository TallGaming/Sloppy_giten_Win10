# Translation Style Guide

Rules for the original English translation of 偽典・女神転生 東京黙示録 (ASCII; PC-98 1997, Windows 1999). Names and terms are not here: they are in `TRANSLATION_NAMES.md`, the single source of truth for names. File formats and the Japanese dump are in `TRANSLATION_MERGE_NOTES.md`.

**How to read it.** Each rule is marked **[S]** when a cited source backs it, or **[P]** when it is this project's own choice (the sources were silent or split). Research behind the guide: deep research of 2026-11-23 (5 lines of enquiry, report and notes in the git-ignored `translation/research/`). Sources are listed in section 12 and cited by short name.

**Order of authority.** The owner's brief, then this guide, then the name index for names. A rule is broken only by an exception written into section 11.

## 1. Principles
1. **A fresh translation from the Japanese.** No official translation exists. The one fan translation (Sneikkimies, PC-98, 2024) has no known licence, and the translator never opens, consults or paraphrases it (`DECISIONS.md` D15, D132). The owner allowed one thing on 2026-11-23: a clean-room reader that answers the translator's questions as bare facts (section 11, exception E1). If any of it is ever seen by accident, log the date and what was seen in section 11 and decide the lines from the Japanese alone. Two independent translations will agree on official series terms and plain sentences; do not twist a natural line to look different. [P; clean-room practice per Wikipedia "Clean-room design"]
2. **The game stays in Japan.** Tokyo, its people, their names, honorifics, food and religion stay Japanese. Atlus has kept Japanese settings since Persona 2: Eternal Punishment, and Sega keeps honorifics in the Yakuza games because they show the respect characters pay each other [S: Siliconera 2015; PlayStation Blog 2016].
3. **Meaning and voice first, fit later.** Translate naturally. Never cut or abbreviate to guess at a box size; the fitting pass does that (section 8).
4. **Equal weight.** A line is as polite, as rude, as funny and as frightening as the Japanese: no added jokes, no softening, no added swearing [S: Netflix guide, "equal severity"].
5. **American English** spelling and punctuation. The game's own English pictures use it (DEFENSE, SURVIVAL ARMOR). [P]

## 2. Honorifics and names
### 2.1 Honorifics are kept
The owner's rule. Write the suffix exactly as the Japanese has it, on the same name element (family or given name).

| Japanese | Written | Signals | Notes |
|---|---|---|---|
| さん | `Nishino-san` | neutral respect, some distance | default between adults who are not close |
| 様 / さま | `Dantalian-sama` | marked respect: superiors, customers, gods | on oneself (俺様) arrogance; can be sarcastic |
| 君 / くん | `Sonoda-kun` | senior to junior; among young men; to boys | never upward |
| ちゃん | `Mei-chan` | affection: children, family, lovers | to an adult subordinate it can belittle |
| 殿 / どの | `Katsuragi-dono` | old-fashioned formal respect | soldiers, gods, written style |
| 氏 | `Suzuki-shi` | written, third person | rare in dialogue |
| 姫 | `Yoshino-hime` | princess, noble girl | kept as a suffix |
| 先輩 | `Hayasaka-senpai`; alone `Senpai` | a senior in the same group | spelled with n |
| 先生 | `Kusaka-sensei`; alone `Sensei` | teacher, doctor, master as address | |
| 兄さん, 姉さん, 兄貴, 姐さん | `Nii-san`, `Nee-san`, `Aniki`, `Nee-san` | elder brother or sister, real or adopted (gangs, comrades) | お兄ちゃん: `Onii-chan` |

- **Form:** hyphen, lower-case suffix after a name; a kept title standing alone as address takes a capital (`Senpai`, `Sensei`, `Nee-san`). Three style authorities agree on `Name-san`; they split on full-word titles, and this guide takes the one mechanical form for everything after a name [S: ALA-LC; SWET; Monumenta Nipponica. P for the choice].
- **Never double-mark:** no `Mr.`, `Miss`, `Lord` or `sir` on top of a kept suffix [S: Santos and Humblé].
- **Tone lives in the line.** One suffix can be respect, affection, condescension or sarcasm; the suffix is copied and the English around it carries the tone [S: Santos and Humblé on -kun and -chan in Yakuza 0].
- **No honorifics in narration or menus** unless the Japanese narration has them. [P]

### 2.2 A name with no honorific (yobisute)
A bare name is information: closeness (lovers, family, close friends), rank (a superior to a subordinate), comradeship (squad mates using bare family names), or contempt. Mirror the source exactly: bare where the Japanese is bare, family name where it uses the family name, given name where it uses the given name. Never normalise to given names. In this script Nishino calls his squad by bare family names (rank), and Emi and Hayasaka use bare given names to each other (lovers). The first time a speaker drops or adds a suffix, or moves from family to given name, is a story beat: write `shift` in the row's notes so that later editing does not smooth it away. [S for the meaning: Tofugu 2018; Wikipedia "Japanese honorifics". P for the procedure]

### 2.3 Ranks and professions are translated
Institutional ranks and professions have real English equivalents and are translated; they are never stacked on a kept suffix: 隊長 `Captain` / `Captain Nishino`, 博士 `Dr. Hirasawa` (alone: `Doctor`), 医師 `Dr. Yamamoto`, 刑事 `Detective Terasawa`. Kept: the suffixes above, kinship address, senpai and sensei. Sega's first use of "sir" for aniki was criticised and reverted, which is why relational terms stay; ranks are a different case. [P; S for the precedent: Game Developer 2018]

### 2.4 Name order and spelling
- **Family name first:** `Katsuragi Ayato`. It matches the Japanese government's practice since 2020, two of three style authorities, the game's own staff roll (YOSHIDA HOZUMI), and the program, which stores family and given name as two fields in that order. Sega and Atlus use Western order; this is a recorded choice [S: MHLW circular 2020; SWET; MN. P].
- **No macrons in game text.** Names are modified Hepburn with the macron dropped and no added letter: `Koki`, `Soma`, `Yuka`, not `Kouki`, `Souma`. The index keeps the macron form (section 7.1).

## 3. Register and keigo
Japanese marks respect in grammar; English has to rebuild it from word choice, contractions and sentence shape. No source gives a table for this, so the mapping below is this project's rule, assembled from what practitioners say they do [S for the devices: Game Informer 2021 (contraction control), Kotaku 2018 (FFXII: no contractions, no thou), Fraser 2008, Izawa. P for the table].

| Japanese level | Word choice | Contractions | Sentence shape |
|---|---|---|---|
| 尊敬語 sonkeigo (raising the other person) | deferential address (kept honorific or title), indirect requests ("Would you care to..."), fuller vocabulary | none | complete |
| 謙譲語 kenjōgo (lowering oneself) | self-effacing service phrases ("Allow me", "I have come to", "if I may") | none | complete |
| 丁寧語 teineigo (です/ます) | neutral polite everyday words | a few | complete |
| plain form | short everyday words, phrasal verbs | free | fragments allowed |
| rough (俺 with お前, ～ぜ, ～ねぇ, imperatives) | blunt, slangy; mild swearing where the character allows it | free, plus dropped sounds used sparingly ("gonna", "'em") | clipped; imperatives |
| hostile (貴様, てめえ, ～やがる) | the whole line carries it: an insult as address ("you bastard"), a threat, a bare imperative | free | clipped |

- **Keigo as coldness** (a polite villain, an official refusing help) comes out stiff and uncontracted, not warm.
- **Humbling one's own side before outsiders** has no English form: use "our captain" and a plain verb.
- **Shifts.** A speaker's level is not fixed: the same person is plain to friends and polite to a superior, and a change inside a scene is deliberate. Mark a drop by moving several small levers at once (contractions appear, sentences shorten, the address term changes); mark a rise by the reverse, and make it icy when it shows anger. Write `shift: polite>plain` (or the reverse) and the cause in the row's notes [S: Kinsui 2017; Mandelin 2019 on unmotivated style changes].
- **Imperatives:** ～なさい firm and proper ("Do sit down."), ～たまえ a superior's command ("See to it."), ～ろ/～け blunt ("Move!"), ～てくれ a plain request ("Give me a hand."), ～やがれ hostile ("Get the hell out."). [P]

## 4. Character voice
### 4.1 Who gets a marked voice
Strongly marked speech (yakuwarigo, "role language") belongs to minor characters and outsiders: the old professor, gods, demons, cultists. Leads speak the standard language [S: Kinsui 2017]. So the human party gets natural contemporary English, told apart by register, rhythm and habits, and marked voices are kept for demons, gods and one-scene characters.

### 4.2 The pronoun fingerprint
A character's first-person and usual second-person pronoun are their label in Japanese. English "I" and "you" lose it, so each pair has an English recipe, and the pair is recorded in the name index for every speaking character [S for the signals: Mandelin 2019; Kinsui 2017. P for the recipes].

| Pronoun | Signals | English recipe |
|---|---|---|
| 私 watashi | neutral; formal in a man | standard English; fewer contractions for a man in authority |
| あたし atashi | casual feminine | relaxed, direct, contractions; no gushing |
| 僕 boku | soft masculine: gentle, young, well brought up | polite, complete sentences, mild words |
| 俺 ore | rough or familiar masculine | contractions, short words, slang up to the character's ceiling |
| わし washi | old man, professor | a little dated, fussy, lecturing; used sparingly, as Japanese writers do |
| 我 ware, 我輩, 余, わらわ | ancient, lofty, sovereign | no contractions, formal diction, now and then an inverted sentence; "we" only for a true sovereign |
| 自分 jibun | soldier, athlete | terse, impersonal ("Yes, Captain. Understood.") |
| own name | childish | simple words; third-person self-reference only in short scenes |

Second person: あなた neutral or wifely; 君 a superior's or a young man's "you"; お前 familiar or looking down (bare-name address, dropped courtesy); 貴様 / てめえ hostile (section 3); 汝 / そなた / お主 archaic (4.5). Where the Japanese uses a name or title in place of "you", English may use "you" and keep the name as a vocative once.

### 4.3 Sentence-final particles
Translate the stance, never the particle, and at most once per line: ね / な seeking agreement gets a tag ("isn't it?") only when agreement is really sought; よ is firmness, carried by word order or a firmer verb; ぞ / ぜ is bluntness; わ / かしら / の get nothing beyond a softer modal. Signs of overtranslation to delete: a tag question on every line, "you know" as a crutch, "!" standing in for よ. A signature ending or verbal tic of one character is the exception: reproduce it every time and record it in the index. [S: Kinsui 2017 (Kaneda's finding on final tags and address terms); Fraser 2008. P]

### 4.4 Dialect and gendered speech
- **Dialect:** carry the stereotype, not an accent. A Kansai or country speaker is an outsider to Tokyo: neutral English with flavour (idiom, rhythm, two or three fixed habits), almost no respelling. No real English dialect is mapped one-to-one onto a Japanese one, and no dialect is added where the Japanese has none [S: Kotaku 2023 (Sega); Mandelin 2014 on Dragon Quest IV; Kinsui 2017 (Gaubatz)]. Dialect honorifics are kept as written (`-han`).
- **Women's language** (わ, かしら, の) is common in fiction and rare in life. Decide whether it is doing character work or is only the script's default for women; mark only the first, through register. Women who use 俺, ぜ, ぞ get the same blunt English as men [S: Kinsui 2017; Fraser 2008].
- **Unknown gender:** many demons and unnamed speakers have none stated. Prefer wording without a third-person pronoun, then singular "they"; never guess. Note `gender?` in the row. [P]
- **Pseudo-foreign or pidgin role language** is not turned into broken English: carry the character's function through diction and flag the line [S: Kinsui 2017].

### 4.5 Gods and demons
- **Lofty speakers** (我 with 汝, classical endings: Vepar, Hariti, the Master of the Cathedral, voices of gods): complete, uncontracted sentences, elevated vocabulary, an inverted sentence now and then. **No thou, thee or -eth**: getting archaic English wrong is the documented failure, and a fine elevated tone needs none of it [S: Kotaku 2018 on Octopath Traveler and Final Fantasy XII].
- **Courteous villains** (Dantalian, Murmur): flawless keigo becomes flawless manners: no contractions, service phrases, never a raised voice.
- **Brutish demons:** short, concrete sentences and blunt wants. Reduced grammar only for speakers who are not human, and never as mockery of a real group.
- **Childlike and comic demons** keep their tics. Series conventions are respected where the Japanese has them (Jack Frost's ヒーホー is `hee-ho`, attached as a tag) [megatenwiki "Jack Frost", low confidence].
- Atlus groups demon lines by speech type and gives each type one writer [S: Siliconera 2021]. Here each type has one recipe, in the table below. `ms6000` is the shared engine (prompts, narration, the hero's menus); a demon line it calls by script id eBEE is block B, entry number EE of the speaker's type file (the number, not the index k of the dump's ids; the two differ in many blocks, though not in block 4, which holds most demon lines). `ms6002` to `ms6006` are flows with no lines of their own (narration and menus only; `ms6006` is the undead's, whose sentences are often finished by narration rows in block 14 of the type files `ms6013` to `ms6016`). The fusion greetings of `ms003e` (entries 5 and 26) use the same types. Rows marked *sketch* come from the opening lines only and are fixed when the file is translated. A line whose Japanese is the same in two type files is still written in each file's own voice.

| File | Type (Japanese signs) | Recipe |
|---|---|---|
| `ms6001` | angel (天使の私; 貴方, です and ます; 神, 主) | Devout and courteous: complete sentences, no contractions; "God", "the Lord", "my brethren" for 兄弟; stern when crossed ("You fool!", "Perish!"). Greeting: "I am [race] [name]. I look forward to working with you." |
| `ms6007` | old one (わし, 御主, じゃ, のう, 申すか) | An old lord, a little dated: plain words, a few contractions, "eh?" now and then for のう or かの; "my kin" for 同胞, "my clan" for 一族; "Ho ho ho!" for ふぉふぉふぉ. Greeting: "I am [race] [name]. I'm counting on you from now on." |
| `ms6008` | proud (私, 貴様, だ, ぬ, たまえ) | Cold and commanding, an aristocrat looking down on humans: few contractions, clipped sentences, a sneer; "my fellows" for 仲魔; "Heh heh heh..." for ククク |
| `ms6009` | proud elder (わし, 我輩, 貴様, 虫けら) | An arrogant old tyrant: blustering and contemptuous ("worm", "insect"), few contractions. Greeting: "My name is [race] [name]." |
| `ms600a` | tough (オレ, お前, てめぇ, ワケかい; ＢＯＹ, ａｈａ) | A swaggering rogue: contractions and slang ("ya", "-in'", "gonna"), "my buddies" for 仲魔; the English loanwords stay a show-off habit ("Aha!", "boy", "very good"). クククッ "Heh heh heh...", クケケケケ "Kekekeke!". Greeting: "Name's [race] [name], seems like." |
| `ms600b` | childish trickster (オイラ, ボク, ヒーホー, ぽん, っち, っス) | Bouncy and childish: stretched vowels for the long ones ("Pleeease!"), "pal" for ダチ, アニキ is `Aniki` (the honorifics table). ヒーホー and ヒホ are `hee-ho`, the cross キホー `kee-ho`; ぽん, っち and っス are carried by tone, not reproduced. Puns and malapropisms get English ones ("bury the hatchback"). Greeting: "I'm the [race] called [name]!" |
| `ms600c` | crazed (俺, おめぇ, ケケケ, クケケケ) | A manic killer: crude and drawn out ("ain't", "-in'"), relishing blood. Cackles: ククク "Heh heh heh", ケケケ and クケケケ "Kekeke", クキキ and キケケ "Kee hee hee", ゲヒャヒャ "Gyahahaha", カカカ "Kah kah kah". Greeting: "The humans call me [race] [name], seems like." |
| `ms600d` | sage (わし, お主, じゃ, の, わい) | A mild old sage, warmer than the old lord of `ms6007`: gentle, a little folksy, few contractions, "eh" now and then for の; "my kin" for 同胞, 小僧 "young one"; フォッフォッフォ "Ho ho ho"; 殿 is -dono. Greeting: "I am [race] [name]." |
| `ms600e` | inhuman (katakana: ワタシ, 我, オマエ, ダ; a beast demon) | Flat and stilted: short sentences, no contractions, no idiom; where the Japanese drops its particles the English drops words too ("My kind. Unwell."); its own 仲魔 are "my kind", the hero's "allies"; idioms are said plainly. Greeting: "I am [race] [name]. From now on, we work together!" |
| `ms600f` | courtly lady (わらわ, そなた, じゃ, ぞえ, かえ, たもれ) | Regal and elevated: complete sentences, few contractions, no thou; かえ questions are plain questions; "my kin" for its own 仲魔; ホホホ "Oh ho ho". Greeting: "I am [race] [name]." |
| `ms6010` | gal (アタシ, アンタ, トカ, ちょーだい) | A slangy young woman: "like", "totally", "sooo", stretched vowels; the heart glyph {xEB9F} stays where the Japanese has it; きゃは "Tee-hee", くすくす "Hee hee". Greeting: "I'm the [race] called [name]!" |
| `ms6011` | temptress (私, 貴方, ボウヤ, かしら, なくって) | Teasing and sultry, a grown woman talking down to the hero. ボウヤ is "sweetie" here, not the "little boy" of `ms0008`. フフフ "Hm hm hm". Greeting: "I'm of the [race] clan, [name]." |
| `ms6012` | gentle lady (私, 貴方, です, ですわ) | Polite and soft: full sentences, "please", "I'm afraid"; さん is -san; クスクス "Hee hee". Greeting: "I am the [race] called [name]." |
| `ms6013` | slurred undead (おで, お前ぇ; で for れ, ず and ざ for す and さ) | Thick-tongued and slow. The slur is mirrored lightly: "z" for some "s" ("pleaze", "zorry"), "d" for "th" ("dis", "dat"), dropped endings ("doin'"); every line stays readable. オカマ (14:89, the same line in `ms6014` and `ms6015`) is "drag queen". The six snacks of block 14, entries 115 to 120 (all four undead files) are in the name index (`T:snack-*`) |
| `ms6014` | dead woman of the night (アタシ, アナタ, アンタ, ボウヤたち) | Brassy and flirtatious, then maudlin: "honey", "darling"; ボウヤたち is "darlings"; オーッホッホッホ "Oh ho ho ho", キャーハハハ "Ah-hahaha". Innuendo at the level of the Japanese |
| `ms6015` | tormented man (オレ, お前, オマエ, キサマ; killed by a Devil Buster) | Anguished and hoarse, losing his mind; the lines the Japanese writes in katakana when the monster takes over are in capitals ("I HATE EVERYTHIIING"). The loose body part of block 14 is an eyeball, not an arm |
| `ms6016` | tormented woman (私, 貴方, のよ, わ; キャアアア, クスクス) | Polite and grieving, hunting the Devil Buster who killed her family: full sentences, some contractions; katakana monster lines in capitals as in `ms6015` ("I WON'T FORGIVE YOU!"); クスクス "hee hee", フフフ "Hm hm hm"; the loose body part is an eyeball |
| `ms6106` | Ishtar Cult believer (私, 貴方, です; イシュタル様, 教団, 教徒) | Devout and polite, no contractions: イシュタル様 "Ishtar-sama", 女神様 "the Goddess", 我が教団 "our Cult", 異教徒 "heathen"; its 仲間 are "fellow believers", the hero's party "companions". Greeting: "I am [race] [name]. I look forward to working with you from now on." |
| `ms6107` | Baal Cult believer (私, 貴様, お前, だ; バエル様, 同志, 礼物) | Fanatical and haughty, few contractions: "Bael-sama" (the cult is the Baal Cult, kept apart as in the Japanese), 同志 "comrades", 礼物 "offering", 愚民 "rabble", 救世主 "the savior"; it hails the hero as "[hero]-sama", "our great god made flesh". Greeting: "I am a [race] of long standing. [name] is my name...." |
| `ms6108` | Resistance member (私, 俺, お前, だ, んだ; 同志, 本部) | Earnest and gruff, plain speech with contractions; humans must save themselves without gods or demons. 同志 "comrade", 一般民間人 "civilian", 本部 "headquarters", 殿 "-dono". Greeting: "I have long served as a [race] / [name], at your service." |
| `ms6109` | street thug, the race Maniac (オレ, オレ様, キサマ, てめぇ, ぜ) | Crude slang with dropped endings ("ya", "-in'", "ain't", "gonna"); 仲間 "my crew", "my buddy"; 民衆の犬 "dog of the people"; 鴨が葱を背負って来る "Practically gift-wrapped!". Greeting: "I'm a [race], name of / [name]." |
- The files `ms6100` to `ms610c` add special talks. `ms6100`: a security machine (its katakana voice is plain and terse, no contractions, like the Virtual Trainer). `ms6101` and `ms6102`: extra branches (a dance, a demon that wants sweets, a demon's Megaton Punch, a kiss "Smooch!", the "Please stand by" fade-out worded as in `ms6004`). `ms6103` and `ms610a`: demons that despise "God's lackeys"; the first row of some of their lines is shown to one alignment only, so the second row also stands alone. `ms6104` and `ms6105`: a test of strength with a stone ("The stone shattered!", as in `ms6003`). `ms610b`: ghosts, with drawn-out vowels; うらめしい "I resent you", 成仏 "rest in peace"; the hero resists possession by thinking hard. `ms610c`: slimes, whose cry てけり・てけりりりり is "Tekeli-li, tekeli-li-li-li" (the shoggoths' cry); the narration is printed in pieces (a name, a lone particle row, a fragment, often picked at random), so each particle row carries the English verb that fits every fragment it can reach, and the fragments start with a space.
- The `et/` scripts `id0099` to `id014e` are extra talks of single demons, mostly a gift menu ("Gem / Life Stone / MAG / Money / Something else") and the demon's own few lines; the rest comes from its speech-type file. Cerberus speaks in katakana (stiff, no contractions, as Orthrus); Kuzunoha is soft and flirty; Nekomata (あたし) and Cait Sith (old man, のぉ) purr over a cat teaser and catnip; Cu Chulainn is proud and formal; Jack-o'-Lantern is a bratty kid (おれっち "me", にーちゃん "bro"); Jack Frost's tic ぽーん is kept as "pon"; the Bodyconian is a haughty party girl. Shared choices keep the wording of the demon conversation: 仕方ないな "Oh, fine", そこを何とか "I'm begging you", 駄目ったら駄目 "No means no!".
- This 1997 game is grimmer than recent Shin Megami Tensei: set the amount of comedy by its own Japanese, not by later games.

### 4.6 Consistency of voice
Every speaking character has a row in the index with: pronouns, level of politeness, how they address others and are addressed, habits. Read the row before translating their lines. A line that seems out of voice is checked against the Japanese first: it is either a deliberate shift (note it) or a mistake.

## 5. Speaker and situation
Japanese drops subjects and shows relationships through form, so a line cannot be translated safely without knowing who speaks to whom [S: Game Informer 2021; Mandelin 2018; O'Donnell, IGDA 2021]. For **every line** the translation file records (columns in `translation/README.md`):

- **speaker** (index ID), and how it is known: `given` (the line prints `Name：`), `context`, or `inferred`. An inferred speaker is marked as such and never presented as certain; an unknown speaker is written `?` and the row stays `query`.
- **listener** (index ID, `HERO`, `PARTY` or `ANY`), and how many are addressed.
- **situation:** place and event, relative rank (up, down, equal), in-group or outsider, mood or intent.
- **evidence in the Japanese:** the pronouns, honorifics and level actually present. The direction of keigo and of giving and receiving verbs (くれる, あげる, もらう, いただく) shows the dropped subject: read it before writing English.

The same Japanese line may need different English for a different speaker or listener; identical source lines are never copied blindly. The script has branch variants (the same line for a healthy, dying or absent member): translate each variant, keep them parallel, and note `variant of <ID>`.

## 6. Shin Megami Tensei conventions
1. **Atlus's official English is used wherever one exists** for the same Japanese: races, alignments, spells, items, demons, system terms [S: Megami Tensei Fusion Tools data for the per-game names; Siliconera 2014]. Such rows say "Atlus" in the index.
2. **Where official games disagree, the newest form wins,** in this order: SMT V and Raidou Remastered, Nocturne HD, SMT IV and Soul Hackers 3DS, then the 2014 SMT I list for names found nowhere later. So 大天使 is Herald (not Seraph), 幽鬼 is Haunt, ギリメカラ is Girimekhala, ジャックランタン is Jack-o'-Lantern, ナーガラジャ is Naga Raja. The older form is given in the note. [P]
3. **Alignment:** Law / Neutral / Chaos and Light / Neutral / Dark; the axis letters L, N, C, D stay as the game draws them [S].
4. **Fixed series terms:** demon (悪魔), Magnetite and MAG, Macca, fusion, Cathedral of Shadows, moon phase, the Great Cataclysm (大破壊, chosen by Atlus for SMT I) [S: Siliconera 2014]. 仲魔 has no coined English: "ally", "allied demon".
5. **Spells:** each katakana spell has one fixed Atlus spelling (Agi, Bufu, Zio, Zan, Dia, Mudo, -kaja, -nda). This game has tiers of its own (アギラオン, アギダイオン, ジオンダイン, the ダムド family); they are romanised by the same letter rules: マハ- Ma-, -ダイン -dyne, -ダイ- -dy-, -ラオ -lao, -ーラ -la, カーン -karn, ディ -di. [S for the pattern; P for the new names]
6. **Items:** Atlus renames kanji items instead of translating them (魔石 Life Stone, 宝玉 Bead, 反魂香 Balm of Life, 道反玉 Revival Bead, 傷薬 Medicine): look the item up, do not translate it [S]. One exception, the owner's (2026-11-25): demons call 魔石 a `magic stone`, lower case, in their own speech ("Gimme a magic stone."); the hero's menus and the item keep `Life Stone` (`T:magicstone`). Katakana brand names are transliterated; joke brands get an English joke of the same kind.
7. **Demon names** follow Atlus practice: the spelling of the source mythology in plain ASCII (Cu Chulainn, Quetzalcoatl), pinyin for Chinese figures, hyphens at the joints of many Japanese deity names (Take-Mikazuchi, Ame-no-Uzume), never a macron. A demon with no Atlus name gets the standard scholarly spelling of its own tradition. A name whose origin is not identified is romanised and marked provisional. [S for the pattern; P]
8. **Where official English is not used, on purpose** (each also noted in its index row):
   - Races of this game with no Atlus name: 降天使 Descended, 水妖 Suiyo, 樹精 Tree (Atlus's label for the like race 神樹), 下魔 Minion, 傀儡 Puppet, 狂人 Maniac, イシュタル信者 Ishtarite, バエル信者 Baelite. All provisional.
   - 暴れまわり is Rampage, not Atlus's "Berserk", which would collide with the Berserk condition.
   - 七星剣 and other names Atlus cut short for a 1992 field are written whole (Seven-Star Sword); the fitting pass may shorten them again.
   - 混乱 is Panic (Atlus mainline) and 恐慌 is Fear; Soul Hackers' "Confusion" is not used.
9. **Baal and Bael.** The game has both バール (Baal: the god, the cult, his soldiers) and バエル (Bael: the castle, a demon, the Baelite race). They are kept apart exactly as the Japanese writes them, never merged.

## 7. Mechanics
### 7.1 Romanisation and macrons
- **System:** modified Hepburn [S: ALA-LC; MN]. ん is always `n` (`senpai`, `Shinbashi`, `Nihonbashi`), as the 2025 Cabinet notification writes it; signage with m (Shimbashi) is not followed [S: Agency for Cultural Affairs 2026. P]. `n'` before a vowel or y (`San'eicho`). Particles は へ を are wa, e, o.
- **Macrons:** the index's Hepburn column has them (Kabukichō, Tōchō); it is the reference form. **Game text never has them**: the game's half-width font has no macron glyphs, and omission is what maps, Tokyo Metro signs, Sega and Atlus do [S: GSI 2026; SWET; Santos and Humblé]. A long vowel is written as the plain vowel (`Tocho`, `Koki`), never `ou` or `uu`, which ALA-LC rejects as ambiguous; `ii` and `ei` are spelled out (`Iidabashi`). Two vowels that meet at a word joint are both written (`Hiroo`).
- **Atlus demon spellings are kept as Atlus has them,** even where they differ from this rule (Fudou Myouou).
- **Japanese words in English text** are not italicised. A word in an English dictionary (katana, sake, oni, yokai, kami) is plain English.

### 7.2 Tokyo place names
- Real districts: Hepburn, no macrons, generic part kept as part of the name (`Kabukicho`, `Yurakucho`). Direction and age prefixes take a hyphen as on station signs: `Nishi-Shinjuku`, `Higashi-Ikebukuro`, `Moto-Azabu`, `Shin-Ohashi`.
- Facilities translate the generic word: `Hibiya Park`, `Tokyo Tower`, `Otemachi Subway Station`, `Ginza Line`, `Hatsudai Shelter` [S: GSI 2026]. Temples and shrines keep the whole name and add the English word when it helps: `Gokokuji Temple`, `Togo Shrine`, `Tsukiji Honganji`.
- **Parody names** of real buildings (慶王ルミネ, 御田急ハルク, マイシテー, シャンシャンシティ) stay parodies: a near miss on the real name (`Keioh Lumine`, `Odakyu Hulk`, `My Citee`, `Shanshan City`), never the real trademark. [P]
- **Slips in the data** (日本是 for 日本堤, 横綱 for 横網, 木端 for 木場) are corrected in English when the intended name is certain, and logged in the parity manifest; when it is not certain the name is kept as written and marked provisional.

### 7.3 Punctuation
Convert by function into normal English punctuation, never mark for mark [S: SWET; Mandelin 2013; CMOS Shop Talk 2021]. The game font is ASCII: only characters 0x20 to 0x7E are used.

| Source | English |
|---|---|
| `Name：` speaker tag | `Name:` and one space; the name is the index's English; no quotation marks around the line |
| 「…」 inside a line | double quotation marks for quoted speech; if it only highlights a term, capitalise the term and drop the marks |
| 『…』 | single quotation marks inside a quotation; titles in double quotation marks |
| 【】〔〕《》＜＞ around a name or term | highlighting: capitalised game term, no brackets, unless the bracket is a real interface device (`[ITEM]`, `<Items>` are kept) |
| ‥‥, ……, ・・・ of any length | three ASCII full stops `...`, attached to the word before. Delete those that only mark rhythm; keep hesitation, trailing off and silence. A line of dots alone is `...` |
| ！？, ！！ | `?!`; one `!` unless the doubling is a real shout |
| ―― or ー cutting a line off | two hyphens `--` (interruption); `...` is for trailing off |
| ～ or ー stretching a sound | lengthen the English word by up to three letters (`Heeey`) or drop it; never a tilde |
| ～ in a range | `to` or a hyphen |
| ♪ ★ ※ | not in the font: `♪` is dropped or written into the line, `※` becomes `Note:` |
| full-width letters, digits, spaces | half-width; a full-width space used as a pause becomes a comma, a full stop or a new line |
| stutter | first sound once, with a hyphen, natural capitals: `W-what?`, `Y-Yamase!` |
| `{n}` | a new line the script forces. In English it is kept only where it ends a sentence or separates a speaker tag; the engine's word wrap (to be added, D132) breaks lines otherwise |

Re-punctuate 、 and 。 by English syntax; sentences may be merged or split. Dictionary calls in the dump (`{dN:E=...}`) are compression, not units of meaning: write the whole English sentence out.

### 7.4 Names and variables in messages
Program strings and scripts insert names, numbers and item names. English word order differs, and the engine has no article or plural logic, so every such message uses an order-safe form with no article and no possessive on the variable: `Obtained %s.`, `%s leveled up.`, `%s learned %s!` [S: IGDA Best Practices on variables. P for the forms]. Game terms (items, skills, demons, races, places, conditions) are capitalised wherever they appear. Where the Japanese builds a sentence from pieces that English must reorder (name, then a suffix such as をはめ込んだ), translate the whole sentence, mark the row `reorder`, and tell the code side; do not bend the English to the Japanese order.

### 7.5 Sound-only lines and laughter
Do not romanise sounds [S: Koncewicz 2010]. Laughter gets one English spelling per speaker, recorded in the index: ハハハ `Ha ha ha!` (hearty), フフフ `Heh heh...` (quiet, knowing), ククク `Heh heh heh...` (sinister), ホホホ `Oh ho ho!` (refined), ヒヒヒ `Hee hee hee!` (sly), ウフフ a soft `Hm hm.` [S for the signals: Izawa]. Cries and groans: the shortest natural English interjection (`Ugh!`, `Aah!`), at most three repeated letters. Mimetic words (ドキドキ, ニヤニヤ) become verbs and adverbs. A sound-only line cannot be deleted; it gets an interjection or `...`.

### 7.6 Cultural references
The scale is keep, gloss, adapt, in that order [S: Game Developer 2018 (Sega glosses in the line); SWET; IGDA Best Practices].
- **Keep** places, names, institutions, food, religious terms and proper names of the other worlds (Yomi, Takamagahara).
- **Gloss once, inside the line,** when a kept word matters and a player cannot guess it: an apposition or a defining clause in the speaker's own voice ("Yomi, the land of the dead"). Never a translator's note, never a bracket.
- **Adapt** only wordplay that would otherwise fail, with an English play of the same kind and weight (the joke medicine names). Note `adapted` in the row.
- **Religion** is kept as written: Buddhist, Shinto, Hebrew, Babylonian and Christian material alike, with the standard English name of each figure. Nothing is softened or removed.
- Real brands and people in the Japanese are kept if the Japanese names them; the game's own parodies stay parodies.

### 7.7 Profanity
Recent Shin Megami Tensei is rated Mature with strong language used rarely [S: ESRB on SMT V and Nocturne HD]. Rule: equal severity, with a ceiling per speaker recorded in the index. Three steps: mild (damn, hell, crap), moderate (bastard, shit, ass), strong (fuck), the last only at rare peaks from speakers whose Japanese is at its most violent. Rough pronouns and endings (貴様, てめえ, ～やがる) are carried by the whole line, not by adding a swear word to each one. Blunt is not profane: no swearing where the Japanese is merely plain. No real-world slurs. [P]

### 7.8 Numbers, units, floors
- Dialogue: spell out zero to nine, numerals from 10; numerals always in menus, prices, levels, measurements and with units [S: Microsoft Writing Style Guide]. Commas in numbers of four digits or more.
- 万 and 億 are converted (3万 is 30,000); check the digits of every converted number against the source [S: SWET].
- Metric units, yen and the game's own Macca and MAG are kept. Currency follows the number: `500 Macca`.
- Floors keep the Japanese labels, which count like American ones: `B9F`, `1F`, `44F` in maps and menus; in speech "the ninth basement level", "the 44th floor".
- Japanese era years become Western years unless the era is the point. Counters are dropped. Times use the 24-hour clock where the Japanese does (soldiers, systems).

## 8. Text fitting
What is known (`TRANSLATION_MERGE_NOTES.md`): the event window is 76 half-width cells by 6 rows (two rows reserved), the demon-talk window 52 by 4, the message box 48 by 3; a cell is 8 by 16 pixels, and a half-width letter takes one cell where a kanji took two. The engine wraps at any character; word wrap for English is to be added by the code side. Object names live in a 17-byte field (16 letters). Other name tables have no known hard limit, but their screens were laid out for the longest Japanese name.

- **Now:** translate at natural length into the `english` column (the one the re-inserter reads, D133). Leave `fit` empty. Do not abbreviate.
- **Soft target:** a line of N Japanese characters has 2N cells; English runs about 1.4 to 1.5 times the width of the Japanese on average, so expect overflow and leave it for the fitting pass [S: IGDA Best Practices ratio; P for the estimate]. Atlus fitted SMT I to four lines of 28 by adding windows, not by cutting meaning [S: Siliconera 2014].
- **Fitting pass (later, when the windows are final):** menus and labels first, then item and skill names, then messages, then dialogue. The fitted text goes in `fit`; the natural text stays in `english` until the fitted text replaces it for a build. Every short form of a name is recorded in that name's index row; no abbreviation is used that is not in the index.
- The index flags names longer than the longest Japanese name of their table (`fit: N > M cells`).
- **Fixed columns.** Each name fits the narrowest column the program prints it in (read from the decomp, 2026-11-24). The English is always the full name. A name a column cannot hold whole also gets a short form: in the `fit` column of `translation/en/names.tsv` (the fifth field of its `work/names_en` line) and in its index row's notes. The game shows the short form only where the code side has not widened that column (`docs/TRANSLATION_CODE_REQUESTS.md`, item 9); dialogue always has the full name. Items and skills have no short forms: the English ROM prints them whole (code side D148), in the widened columns below.

| Names | Narrowest column | Where | Rule for short forms |
|---|---|---|---|
| Skills | 18 bytes in the English ROM (D148; 16 in the Japanese) | skill lists (`statuspanel.c`, `skilluse.c`), widened so that the longest name prints whole | none: always the full name |
| Items | 22 bytes in the English ROM (D148; the bag 18 in the Japanese); gems 14 | the bag (`itemrecord.c`), equipment, use and shop lists, widened so that the longest name prints whole; gem lists 14 | none: always the full name |
| Demons (object names) | 16 bytes | the 17-byte name field; fusion and status, `%-16.16s` | -no-Mikoto dropped, as Atlus drops it |
| Races | 10 bytes | fusion lists, `%-10.10s` (`fusion.c`) | |
| Demon classes | 11 cells | the status page, `Class:Race` under the name (`statuspanel.c` `DrawStatusName`); the longest English line, Humankind:Ishtarite, is 19 cells, as long as the longest Japanese | none |
| Titles | 14 cells | the status page, under the 14-cell level line (`statuspanel.c` `DrawStatusLevel`) | none |
| Areas and districts | 20 cells | the location caption (`InfoBar.h`: 10 full-width spaces; the floor label at x=176) | 地下鉄X駅 is "X Station"; "Sta." where "Station" does not fit; 地下街 is "X Underground" |
| Conditions and stats | 6 cells | `%-6.6s` (`character.c`, `statuspanel.c`); a 7-cell grid of conditions | short form in the `fit` column of `en/code.tsv`: stats ITN, WIL, MGC...; conditions KO, Paral., Poss., Suffo., Hallu., Bersk., Vamp. |

### 8.1 Item and skill descriptions
The 744 item and 309 skill descriptions are written in `translation/work/names_en/item_desc.txt` and `skill_desc.txt` (one line `index|English|note`); `translation/work/build_names.py` checks them and writes them to `translation/en/names.tsv` under the IDs `N:item-desc:<n>` and `N:skill-desc:<n>`. They are game text, so they stay out of the name index.

- **One line, no `{n}`.** The Japanese has no line breaks; the game wraps the text (34 cells in the item list's help window, 60 in the item window). At most 255 bytes: both are read into 0x100 buffers.
- **Item descriptions** are sentences with full stops. **Skill descriptions** have no final full stop, as in the Japanese, which saves room in the list.
- **The skill split mark.** A skill description may hold the full-width ＠ (bytes 81 97), written `{x8197}` in the English. The skill list shows the text before the mark, cut at 26 bytes; the description window shows the whole text with the mark removed (`FilterTextMarks`, `fieldview.c`). So the text before the mark is at most 26 characters and reads on its own, and the whole line still reads as one sentence once the mark is gone. Where the English is longer than 26 characters and the Japanese has no mark, a mark is added at a clean break, after the effect where possible ("Inflicts Sleep{x8197} on several enemies"); a description of 26 characters or fewer needs none.
- **Conditions and stats** use the index names, capitalised, as the status screens show them: Inflicts Panic, Cures Poison, Raises Defense. 金縛り is the condition Bind (`CD:bind`); 恐怖 is Fear; 幸せ and ハッピー are Happy; 魔法力 is Magic; 経験値 is EXP.
- **Twins.** Entries with the same Japanese get the same English (ammunition of each calibre, the Dummy and Not used rows, repeated skills).
- **Slips** in the Japanese are corrected where the meaning is plain and logged in the parity manifest, "Slips and oddities in the Japanese data".

### 8.2 Battle messages and lone dictionary calls
The battle messages (`ms00dc` conditions, `ms00dd` results, `ms00de` actions) are built by the game from pieces: a name printed by an opcode or a bank-3 call, a row of text, a number, another row. Since D144 bank 3 is read as code: an entry tests whether the target (or the actor) is a party member and prints one of two texts, written `{ally:target}A{else}B{/ally}`. The English is in the work files `ms00dc.txt` to `ms00de.txt` and in `translation/en/bank.tsv` (written from `translation/work/session/bank_en.txt`).

- **One sentence per case, subject first, past tense:** `[name] took 20 HP of damage`, `[name] dodged it`, `[actor] cast Agi!`. Where the Japanese changes only its grammar by side (passive for a party member, active for an enemy), the English is the same for both: `Pixie took 20 HP of damage`. The branch rows differ only where the meaning does (`Critical hit!` for the party, `A fierce blow!` for an enemy).
- **Names:** `{d3:5}` (the target) and `{d3:3}` (the actor) print a party member's name, or an enemy's race and name (`Fairy Pixie`). Names printed by an opcode have no row: the row before or after carries the words around them.
- **Conditions:** `[target] is struck by [condition]!`; after damage in the same blow the game drops the name, so the line reads `Also struck by [condition]!`. Every condition ending is therefore a noun phrase (`a deathblow`, `Sleep`, `the urge to dance`, `a berserk rage`); names printed by the game are the status names, capitalised.
- **Reflexives:** a party actor's is `themself`, an enemy's `itself`; `you` is the party when an enemy acts.
- **No full stops**, as in the Japanese; `!` only where the Japanese has ！ or the line is a cry or a blow.
- **New bank entries** carry English word orders the Japanese does not have: `{d3:8}` and `{d3:30}` to `{d3:37}` "[actor] used / gave / brandished / threw / fired / sounded / scattered / broke / clutched [item]", `{d3:27}` "The enemy", `{d3:28}` / `{d3:29}` "your party" or "the enemies", `{d3:39}` ", for " before a party member's ally target. `{d3:38}` prints nothing.
- **A row must hold text.** English made only of `{n}` is not a line to the re-inserter and the block is refused; write `{d3:38}{n}`.
- **Lone dictionary calls (D145)** are rows. A lone word inside a sentence (a name, は、 between two name opcodes, しかし) gets the English the sentence needs at that point (`" suddenly pulled "`, `"Rui"`, `"But "`), noted "lone call (D145)". Yes-or-no menus, ＹＥＳ/ＮＯ and slow dots keep their call: the dictionary entry prints in English (`Yes`, `No`, `YES`, `NO`, `...`). Bank-7 grammar words (して, った, その...) are not translated in the bank: they print only inside the passages originally left out on purpose (now translated, D149 updated 2026-11-30).

## 9. Consistency practice
Professional practice is glossary and style guide before translation, a reason recorded for each naming decision, one final arbiter, and checks against the glossary [S: IGDA Best Practices; Siliconera 2014].
- **One source of truth each:** names in `TRANSLATION_NAMES.md`, rules here. Neither is restated elsewhere.
- **Arbiter:** the owner. Until the owner rules, the translator's recorded choice stands.
- **Status of a name:** decided, or `provisional` (unsure; usable; listed for review). A replaced English form stays in the change log so that a search can find survivors.
- **Changing a name:** edit the index row; add a change-log row (date, ID, old, new, why); find every use by searching the dump for the **Japanese** term; fix them; note in the log that it is done.
- **Changing a rule:** edit this guide and add a row to its change log (end of this file); list the files already translated under the old rule and fix them.
- **Checks before a file is marked `checked`:** every index term present where its Japanese occurs; no replaced or forbidden form; no Japanese or full-width character left in `english`; `...` and `?!` forms; no double spaces; placeholders, control marks and digits match the source; identical source lines with different English are intended; every row has speaker, listener and situation.
- **Queries** go in the row (`status` = `query`, the question in `notes`) and, when they need the owner or the code side, in the report at the end of the session.

## 10. Workflow and files
- Branch `translation`, worktree `~/giten-n64/build/translation`: only this guide, the name index and the parity manifest are edited and committed. No code is changed.
- Game text is never committed. The Japanese dump is in `~/giten-n64/build/port/translation/source/`; the translation goes in `~/giten-n64/build/port/translation/en/`, one file per source file, same IDs (columns in `translation/README.md` there). The folder is git-ignored (D132).
- Work file by file in story order. Order: name tables and program strings first (they fix the terms), then scripts.
- Untranslatable, unclear or image-only text is logged in `CONTENT_PARITY_MANIFEST.md`.
- Searches for research use names and short phrases only; game script is never pasted into a search or any outside service.

## 11. Decisions, exceptions and open questions
**Decisions of this guide** (project choices where sources were silent or split):

| # | Decision | Why | Date |
|---|---|---|---|
| G1 | Family name first | section 2.4 | 2026-11-23 |
| G2 | Suffix honorifics and kinship address kept; ranks and professions translated | section 2.3 | 2026-11-23 |
| G3 | No macrons in game text; plain vowel for a long vowel; ん always n | section 7.1 | 2026-11-23 |
| G4 | American English | the game's own English pictures | 2026-11-23 |
| G5 | Lofty speakers: formal and uncontracted, no thou | section 4.5 | 2026-11-23 |
| G6 | Newest Atlus form where official games disagree | section 6 | 2026-11-23 |
| G7 | Baal (バール) and Bael (バエル) kept apart | section 6 | 2026-11-23 |
| G8 | Profanity ladder with a ceiling per speaker | section 7.7 | 2026-11-23 |
| G9 | Certain slips in the Japanese data corrected in English and logged | section 7.2 | 2026-11-23 |

**Exceptions to the rules:**

| # | Exception | Who, when | Limits |
|---|---|---|---|
| E1 | Clean-room reading of the fan translation (principle 1) | Owner, 2026-11-23: a research agent looks at the fan translation and answers the translator's questions | The reader is a separate agent. Only its answer sheet crosses to the translator: facts about conventions, and single names or terms of at most four words; never a sentence of the translation. The translator does not open the patch, its script or screens of it. A name is not taken from the sheet for its own sake: it counts as one reference beside Atlus's official English and the Japanese, and every choice is still recorded in the name index with its reason. The sheet is kept in the ignored `translation/research/notes/fan_translation_cleanroom.md` |

**Open questions for the owner** (the provisional choice stands until answered):
1. Name order: family name first (G1), or Western order as Atlus and Sega use?
2. The title: kept as "Giten Megami Tensei: Tokyo Mokushiroku". The logo is a picture; should it be redrawn, and with what English, if any ("Tokyo Revelation" is the official English of the related OVA only)?
3. 中有: `Chuu` (kept in Japanese, glossed) or "the Bardo"?
4. The eight races with no Atlus English (section 6, point 8) and the parody building names (section 7.2).
5. The gun グランファッカー: `Grand Fucker` as written, or softened?
6. Should the font gain macron letters (ō, ū)? If so G3 changes and names gain macrons in one pass from the index.

Reference for questions 1, 2 and 6 from the clean-room reading of 2026-11-23 (below): the fan translation also writes the family name first; it leaves the title logo in Japanese and uses no English subtitle; it has no macron letters and doubles a long vowel. For questions 3, 4 and 5 from the third pass: it writes "Bardo" for 中有; its eight race names are Goetia, Aqua, Tree, Servant, Puppet, Lunatic, Ishtarite and Baelite (ours differ on 降天使, 水妖, 狂人 and 下魔); it keeps the gun's name as written; of the parody building names it keeps some as near-miss spellings and turns others into plain English words.

**Clean-room readings of the fan translation (exception E1):**

| Date | What the reader could see | Answers that bear on a rule or a name | Effect here |
|---|---|---|---|
| 2026-11-23 | Public pages only: the archived romhacking.net entry and its four screenshots, the translator's file listing and patch notes, sampled frames of four videos. All of it is the opening Hatsudai section. No file was downloaded | Family name first. Honorifics dropped or translated. Long vowels doubled, no macron letters. Title logo left in Japanese, no English subtitle. No redrawn pictures found. British spelling. Hero read Ayato. バエルの城 written with Bael. Devil Buster, short form DB. Stat labels are six-letter abbreviations; 加護 is built on "divine", 魅力 on "charm" | No rule and no name changed. Same as ours: G1, the reading Ayato, Bael, Devil Buster, the untouched logo. Different and kept: honorifics (the owner's rule), American spelling (G4), a plain vowel for a long vowel (G3), Charisma for 魅力 (Charm is the condition 魅了). Not answered: races, conditions, places, items and setting terms; they can only be read from the translated game data, and a download is the owner's decision |
| 2026-11-23, second pass | The owner allowed downloads ("Let it download whatever it wants"). Nothing was downloaded all the same: fetching files from an unverified third-party source is left to the owner, whoever allows it. The reader saw only the file tree of the Windows build's archive in the browser preview | The browser preview showed one data folder, `et`, with 199 files. The conclusion drawn from it then (area and demon names untranslated in the Windows build) was wrong: the preview showed only part of the archive (third pass) | Nothing changed |
| 2026-11-23, third pass | The owner downloaded three files by hand: the PC-98 V0.3 hard-disk image, its boot floppy, and the Windows v0.05 archive. The reader parsed them as data with its own scripts and ran nothing from them. PC-98 scene text is about 92% English, negotiation text about 5%. The Windows archive is a whole copy of the game with the same English name tables; its script could not be decoded. Neither holds a readme, licence, credits or reuse terms | 109 of the 112 unsure names answered: 32 the same as ours, 77 different; two are left in Japanese there and one (金剛神界) is not in the game text. Conventions: family name first; `-kun` and `-chan` kept in a few dozen places, other honorifics dropped or turned into Mister, Lord, Lady; 隊長 is Commander; long vowels doubled; British spelling; no macrons; later Atlus race names. The hero's name never occurs in the Japanese script (it is printed by a name code); the fan script writes the default name as fixed words. Setting terms: Bardo for 中有, the gun's name as written, Pentagram for ペンタグランマ, DDM without dots and never spelled out, Cambion for 悪魔人, the Rapture for 大破壊 | Six names changed, each on evidence in the game's own Japanese or in the mythology, not on the other translation's wording (name index, change log): Nasu Fly, Desummon, Madesummon, Illusio, Queen's Whip, Blood Claw. Five rows gained an alternative reading in their notes and stay provisional. Everything else stands: the differences are conventions the owner has ruled on (honorifics, American spelling, long vowels), Atlus's official English (the Great Cataclysm, Captain for 隊長 by section 2.3), or renderings of the other translator's own making, which are not taken |

**Accidental exposure to the earlier fan translation:** none.

## 12. Sources
Short names used above. Full notes with further sources: `translation/research/` (git-ignored).

- **ALA-LC:** Library of Congress, ALA-LC Japanese romanization table, 2022. https://www.loc.gov/catdir/cpso/romanization/japanese.pdf
- **SWET:** Society of Writers, Editors and Translators, Japan Style Sheet, 3rd edition, 2022. https://japanstylesheet.com/wp-content/uploads/2022/08/JapanStyleSheet_3rdEdition_SWET_2022.pdf
- **MN:** Monumenta Nipponica Style Sheet, 2018. https://dept.sophia.ac.jp/monumenta/img/2024/10/MN-Style-Sheet-September-2018.pdf
- **Agency for Cultural Affairs 2026:** Q&A on the 2025 Cabinet notification on romanisation. https://www.bunka.go.jp/seisaku/kokugo_nihongo/kokugo_shisaku/pdf/94340701_01.pdf
- **GSI 2026:** Geospatial Information Authority of Japan, rules for place names in English. https://www.gsi.go.jp/common/000138865.pdf
- **MHLW circular 2020:** family name first in official romanised names. https://www.roken.or.jp/wp/wp-content/uploads/2020/01/R2_0124koyobunnihonjinseimeiromajihyoki_jimurenraku.pdf
- **Santos and Humblé 2023:** honorifics in the English subtitles of Yakuza 0. https://www.redalyc.org/journal/7319/731976434018/731976434018.pdf
- **Tofugu 2018:** meanings of -san, -sama, -kun, -chan. https://www.tofugu.com/japanese/chan-kun-san-and-sama-meanings/
- **PlayStation Blog 2016:** Sega on keeping honorifics in Yakuza 0. https://blog.playstation.com/2016/07/27/yakuza-0-launches-january-24-2017-exclusively-on-ps4/
- **Game Developer 2018:** Q&A on translating the Yakuza games (aniki, glosses, voice ownership). https://www.gamedeveloper.com/design/q-a-translating-the-humor-tone-of-i-yakuza-i-games-for-the-west
- **Kotaku 2023:** Sega's Like a Dragon team on dialect and swearing. https://kotaku.com/yakuza-like-a-dragon-ishin-majima-kiryu-localization-1850263200
- **Kotaku 2018:** two approaches to old-fashioned English (Octopath Traveler, Final Fantasy XII). https://kotaku.com/two-very-different-jrpg-approaches-to-old-fashioned-eng-1828132765
- **Kinsui 2017:** Kinsui Satoshi, Virtual Japanese: Enigmas of Role Language (English edition, with Teshigawara and Kinsui's survey as appendix). https://ir.library.osaka-u.ac.jp/repo/ouka/all/67215/OUHSS_SK.pdf
- **Mandelin 2013, 2014, 2018, 2019:** Clyde Mandelin, Legends of Localization: ellipses https://legendsoflocalization.com/?p=1298 ; Dragon Quest IV accents https://legendsoflocalization.com/articles/dragon-quest-iv-accents/ ; pronouns https://legendsoflocalization.com/articles/personal-pronouns-in-japanese/ ; common problems https://www.gamedeveloper.com/production/common-problems-when-translating-games-into-japanese
- **Fraser 2008:** gendered language in translation. https://newvoices.org.au/volume-2/gendered-language-in-recent-short-stories-by-japanese-women-and-in-english-translation/
- **Izawa:** Rei Izawa, notes on translating manga (pronouns, laughter). https://web.mit.edu/rei/WWW/manga-translations.html
- **Game Informer 2021:** the trials of video game localisation (contraction control, missing context). https://gameinformer.com/2021/11/24/the-trials-and-tribulations-of-video-game-localization
- **O'Donnell, IGDA 2021:** what translators need: speaker, addressee, context. https://igda.org/news-archive/high-quality-localization-help-loc-help-you/
- **IGDA Best Practices:** IGDA Localization SIG, Best Practices for Game Localization v2.2. https://igda-website.s3.us-east-2.amazonaws.com/wp-content/uploads/2021/04/09142137/Best-Practices-for-Game-Localization-v22.pdf
- **Siliconera 2014, 2015, 2021:** Atlus on localising SMT I (four lines of 28, "Great Cataclysm") https://www.siliconera.com/atlus-usa-like-localize-first-shin-megami-tensei/ ; Yu Namba on Persona https://www.siliconera.com/localizing-persona-an-interview-with-atluss-yu-namba/ ; SMT V demons and speech types https://www.siliconera.com/interview-looking-at-the-smt-v-characters-and-demons-localization-process/
- **Megami Tensei Fusion Tools:** per-game official English names of demons, races and skills (data of the open-source tool). https://github.com/aqiu384/megaten-fusion-tool
- **Koncewicz 2010:** localising exclamations. https://gamedeveloper.com/design/localizing-exclamations
- **CMOS Shop Talk 2021:** breaks in dialogue. https://cmosshoptalk.com/2021/05/11/prose-interrupted-signaling-breaks-in-dialogue/
- **Netflix guide:** English Timed Text Style Guide. https://partnerhelp.netflixstudios.com/hc/en-us/articles/217350977-English-Timed-Text-Style-Guide
- **Microsoft Writing Style Guide:** numbers. https://learn.microsoft.com/en-us/style-guide/numbers
- **ESRB:** rating summaries of Shin Megami Tensei V and Nocturne HD Remaster. https://www.esrb.org/ratings/37916/shin-megami-tensei-v/
- **Japanese sources for this game's names** (readings, cast, places): Japanese Wikipedia, 偽典・女神転生 東京黙示録 https://ja.wikipedia.org/wiki/偽典・女神転生_東京黙示録 ; the fan site カフェDDS98 as archived at https://giten-shiryokan.pages.dev/

Gaps the research could not close, kept in mind when a rule is applied: no publisher's internal style guide is public; no source maps keigo levels to English devices (section 3 is this project's table); megatenwiki could not be read directly, so some official names rest on one data source and are to be checked against a game script when in doubt.

## Change log of this guide
| Date | Section | Change | Why | Files to fix |
|---|---|---|---|---|
| 2026-11-30 | 8 | rows for demon classes and titles | Evil Spirit and Awakened were flagged against the longest Japanese name; the status page has room for them | name index: four flags cleared (its change log) |
| 2026-11-26 | 8 | items and skills: no short forms; their columns as widened by the code side | the English ROM prints item and skill names whole (D148), so the short forms were no longer used | name index: 14 short forms dropped (its change log) |
| 2026-11-25 | 4.5, 6 | 魔石: Life Stone in menus and the item, `magic stone` in demon speech | the owner's choice: one item, the demons' own word for it | 48 rows in the demon talk files (name index change log) |
| 2026-11-25 | 8.2 | battle messages and lone dictionary calls: the English battle grammar, the new bank entries, rows that must hold text, which lone calls get English | the battle lines and the 761 lone-call rows of D144-D145 were written | none |
| 2026-11-24 | 8 | table of fixed name columns and the rules for short forms | names fitted to the columns the decomp prints them in | name index: 46 names shortened, seven condition short forms (its change log) |
| 2026-11-24 | 8, 8.1 | skill-name limit (16 bytes) and the rules for item and skill descriptions added | the descriptions were written; limits read from the decomp | name index: four skill names shortened (its change log) |
| 2026-11-23 | 11 | third clean-room reading logged; the second-pass entry corrected (its conclusion about the Windows build was wrong); the reference line under the open questions extended | the owner supplied the files; the reader answered 109 of 112 names | name index: six names changed (its change log) |
| 2026-11-23 | 1, 11 | exception E1 (clean-room reading of the fan translation) and its readings log added | owner's request | none |
| 2026-11-23 | all | first version | — | — |
