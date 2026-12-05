# Adding a Campaign Level

Create a file named levels/actN_levelM.json (N = 1..4, M = 1..5).

Example:

    {
      "act": 3,
      "level": 2,
      "seed": 20261205,
      "title": "Single Rotation",
      "description": "Repair the unbalanced search tree.",
      "initialValues": [30, 20, 40, 50],
      "secondaryValues": []
    }

act and level identify the campaign position. seed records the reproducible generation seed. title and description describe the mission. initialValues contains the primary tree/heap input sequence. secondaryValues contains a second sequence where needed (for example, an inorder traversal). The current loader supports up to 32 integers per sequence.

Keep the JSON valid and use distinct BST/AVL keys unless duplicate handling is the purpose of the mission. Missing or invalid files fall back to the original built-in level setup, preserving the existing campaign.