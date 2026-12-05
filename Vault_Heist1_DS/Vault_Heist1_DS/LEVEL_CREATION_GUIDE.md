# Level Creation Guide

The campaign currently has **4 Acts × 5 levels = 20 fixed level slots**. The level-selection screen and progression logic are still fixed to those 20 slots. A JSON file can configure an existing slot; creating a twenty-first slot requires C++ changes as well.

## 1. Find the level file

Files are stored in:

```
levels/actN_levelM.json
```

- `N`: Act number from 1 to 4
- `M`: Level number from 1 to 5

For example, `levels/act3_level2.json` configures Act 3, Level 2.

## 2. JSON fields

```json
{
  "act": 3,
  "level": 2,
  "seed": 20261216,
  "title": "Act 3 Level 2 - Single Rotations",
  "description": "Identify and perform the correct AVL rotation.",
  "initialValues": [30, 20, 40, 50],
  "secondaryValues": []
}
```

| Field | Meaning and current use |
|---|---|
| `act`, `level` | Must match the file's act and level. The loader rejects mismatches. |
| `seed` | Non-zero seed loaded into the seeded random generator when the level is selected. |
| `title`, `description` | Displayed on the level-introduction screen. |
| `initialValues` | Initial integer sequence. Used to initialize the Binary Tree, BST, AVL Tree, or Heap for supported levels. |
| `secondaryValues` | Second integer sequence. Currently consumed by Act 1 for the inorder traversal paired with preorder. Other Acts do not currently use it. |

Each integer array supports up to 32 values. Keep JSON syntax valid. The loader checks the act, level, seed, title, description and primary array before accepting a file.

## 3. Important gameplay limitations

The JSON files configure starting data and mission text; they do **not** define all gameplay rules. Correct-answer checks, controls, win conditions, hints and scoring are still implemented in `Game.cpp`.

Some examples:
- Act 1 uses `initialValues` as preorder and `secondaryValues` as inorder.
- Act 2 Level 5 is a manual BST-building mission; its insertion sequence and interaction logic remain in C++.
- Act 3 Level 3 constructs its LR/RL rotation examples in the interaction logic.
- Act 4 keeps each level's alarm limit and operation rules in C++; JSON supplies the starting heap array.

Changing a JSON array can make a puzzle's hard-coded expected answer invalid. When changing a puzzle's structure, update and test its validation logic in `Game.cpp` as well.

## 4. Adding a new level slot beyond the existing 20

A JSON file alone is not enough. You must also update:
1. The fixed act/level bounds in `LevelRepository::load`.
2. The progression arrays and unlock logic in `Game.h` and `Game.cpp`.
3. The level-selection screen and next-level navigation.
4. The gameplay setup, mission instructions, hints and answer validation.
5. The automated tests and this guide.

After editing a level file, run the model/level-data test suite from the project directory. It loads all 20 configured files and checks their metadata.
