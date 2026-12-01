# Translator documents

The translator's documents for the English translation: the rules, every name and term, what is still untranslated, how the English goes into the game, and the research behind it all. They were written in the workspace of the game's N64 port (a separate, private project), where the translation was made, and are copied here as they stood on 2026-11-30.

**Paths and decision numbers in them refer to that workspace.** `~/giten-n64/build/...`, the branches `translation` and `m7-playthrough`, `tools/text/`, `n64/` and decisions such as `D132` all belong to the N64 port, which is not part of this repository. The rules, names and conventions apply here unchanged.

**No game script is here.** These files name lines by ID only. The name index and some research notes list Japanese names and terms next to their English; the game's lines themselves are not in this repository.

## Read first

| File | What it covers |
|---|---|
| [`WORKSPACE_GUIDE.md`](WORKSPACE_GUIDE.md) | The translator's workspace: where the lines are, what each tool does, the commands in order, and the binding rules. Start here. |
| [`TRANSLATION_STYLE_GUIDE.md`](TRANSLATION_STYLE_GUIDE.md) | The translation's rules: honorifics and names, register, each character's voice, Megami Tensei conventions, punctuation, fitting text to the windows (section 8), battle grammar and dictionary calls (8.2), decisions and exceptions (11). |
| [`TRANSLATION_NAMES.md`](TRANSLATION_NAMES.md) | The single source of truth for every name and term: characters and how each speaks, factions, stats, conditions, races, demons, skills, items, areas and districts. A new name is added here first. |
| [`UNTRANSLATED_LINES.md`](UNTRANSLATED_LINES.md) | What is still Japanese and why, by line ID. |
| [`TRANSLATION_MERGE_NOTES.md`](TRANSLATION_MERGE_NOTES.md) | The text formats and how English goes back into the game. |

## Between the translation and the code

| File | What it covers |
|---|---|
| [`TRANSLATION_CODE_REQUESTS.md`](TRANSLATION_CODE_REQUESTS.md) | What the translator asked the code side for. The translator does not edit game code. |
| [`TRANSLATION_CODE_STATUS.md`](TRANSLATION_CODE_STATUS.md) | The code side's answers: what is done for each request. |
| [`TRANSLATION_INDEX.md`](TRANSLATION_INDEX.md) | The code side's index of the text tools, the English build and the on-screen tests. |

## Research

| File | What it covers |
|---|---|
| [`research/STYLE_STANDARDS_REPORT.md`](research/STYLE_STANDARDS_REPORT.md) | "Keep the Honorifics, Rebuild the Voice": the research report the style guide is built on. |
| [`research/notes/honorifics_names_romanisation.md`](research/notes/honorifics_names_romanisation.md) | Honorifics, name order and romanisation practice in Japanese-to-English game translation. |
| [`research/notes/register_voice_speaker.md`](research/notes/register_voice_speaker.md) | Register, character voice and speaker context. |
| [`research/notes/mechanics_consistency.md`](research/notes/mechanics_consistency.md) | Mechanics and consistency: variables in text, plurals, line breaks, glossaries. |
| [`research/notes/smt_official_terminology.md`](research/notes/smt_official_terminology.md) | Atlus's official English terms for Megami Tensei races, skills and concepts. |
| [`research/notes/giten_cast_places_terms.md`](research/notes/giten_cast_places_terms.md) | The game's cast, factions, places, terms and demon roster (names and facts only). |
| [`research/notes/fan_translation_cleanroom.md`](research/notes/fan_translation_cleanroom.md) | A separate reader's answers about the unofficial fan translation by Sneikkimies, under the clean-room exception E1 (style guide section 11). The translator never read the fan translation itself. |

## Image survey

Which of the game's pictures carry Japanese writing, and what each says, used to choose the pictures redrawn in English (`patches/pictures/`).

| File | Pictures |
|---|---|
| [`image_survey/fc-big-000-018.md`](image_survey/fc-big-000-018.md) | fc-big 000 to 018 |
| [`image_survey/fc-big-019-037.md`](image_survey/fc-big-019-037.md) | fc-big 019 to 037 |
| [`image_survey/fc-big-038-056.md`](image_survey/fc-big-038-056.md) | fc-big 038 to 056 |
| [`image_survey/fc-big-057-073.md`](image_survey/fc-big-057-073.md) | fc-big 057 to 073 |
| [`image_survey/fc-small-wall-bmp.md`](image_survey/fc-small-wall-bmp.md) | fc-small, the wall textures and bmp-big-001 |
