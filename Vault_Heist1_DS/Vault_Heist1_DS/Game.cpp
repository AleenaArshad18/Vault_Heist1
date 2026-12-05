#include "Game.h"
#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
using namespace sf;
using namespace std;
//comment 2.2
// Counts nodes so the level-order traversal can use an array queue.
int countBinaryNodes(Node* node)
{
    if (node == nullptr) return 0;
    return 1 + countBinaryNodes(node->left) + countBinaryNodes(node->right);
}

// Adds a value to the traversal result using a string.
void appendTraversalValue(string& result, int value)
{
    if (!result.empty()) result += " -> ";
    result += to_string(value);
}

// Recursive preorder, inorder and postorder traversal.
void buildDepthTraversal(Node* node, int order, string& result)
{
    if (node == nullptr) return;

    if (order == 0) appendTraversalValue(result, node->data);

    buildDepthTraversal(node->left, order, result);

    if (order == 1) appendTraversalValue(result, node->data);

    buildDepthTraversal(node->right, order, result);

    if (order == 2) appendTraversalValue(result, node->data);
}

// ACT 1 helpers: collect traversal sequences from the actual tree.
void Game::collectBinaryPreorder(Node* node, int output[], int& count)
{
    if (!node || count >= 32) return;
    output[count++] = node->data;
    collectBinaryPreorder(node->left, output, count);
    collectBinaryPreorder(node->right, output, count);
}

void Game::collectBinaryPostorder(Node* node, int output[], int& count)
{
    if (!node || count >= 32) return;
    collectBinaryPostorder(node->left, output, count);
    collectBinaryPostorder(node->right, output, count);
    output[count++] = node->data;
}

Node* Game::findBinaryDataNode(Node* node, int value)
{
    if (!node) return nullptr;
    if (node->data == value) return node;
    Node* found = findBinaryDataNode(node->left, value);
    if (found) return found;
    return findBinaryDataNode(node->right, value);
}

VisualNode* Game::findBinaryVisualNode(VisualNode* node, int value)
{
    if (!node) return nullptr;
    if (node->value == value) return node;
    VisualNode* found = findBinaryVisualNode(node->left, value);
    if (found) return found;
    return findBinaryVisualNode(node->right, value);
}

int Game::getBinaryNodeHeight(Node* node)
{
    if (!node) return 0;
    int left = getBinaryNodeHeight(node->left);
    int right = getBinaryNodeHeight(node->right);
    return 1 + (left > right ? left : right);
}

void Game::initializeBinaryInteraction()
{
    for (int i = 0; i < 4; ++i)
    {
        binaryTraversalProgress[i] = 0;
        binaryTraversalCounts[i] = 0;
        binaryTraversalDone[i] = false;
        for (int j = 0; j < 32; ++j) binaryTraversalExpected[i][j] = 0;
    }

    binaryTree.preorderRecursive(binaryTraversalExpected[0], binaryTraversalCounts[0]);
    binaryTree.inorderRecursive(binaryTraversalExpected[1], binaryTraversalCounts[1]);
    binaryTree.postorderRecursive(binaryTraversalExpected[2], binaryTraversalCounts[2]);
    binaryTree.levelOrderIterative(binaryTraversalExpected[3], binaryTraversalCounts[3], 32);

    binaryTraversalMode = 0;
    binaryDraggingToken = false;
    binaryDraggedToken = -1;
    binaryPlacedCount = 0;
    binaryReconstructionDone = false;
    for (int i = 0; i < 5; ++i)
    {
        binaryPlacedValues[i] = 0;
        binarySlotFilled[i] = false;
    }

    binaryRoomCount = 0;
    binarySelectedRoom = -1;
    for (int i = 0; i < 32; ++i)
    {
        binaryRoomValues[i] = 0;
        binaryRoomHeightExpected[i] = 0;
        binaryRoomHeightEntered[i] = 0;
        binaryRoomHeightDone[i] = false;
        binaryMirrorOrder[i] = 0;
        binaryMirrorNodeDone[i] = false;
    }
    collectBinaryPreorder(binaryTree.getRoot(), binaryRoomValues, binaryRoomCount);
    for (int i = 0; i < binaryRoomCount; ++i)
    {
        Node* room = findBinaryDataNode(binaryTree.getRoot(), binaryRoomValues[i]);
        binaryRoomHeightExpected[i] = getBinaryNodeHeight(room);
    }

    binaryLcaFirstRoom = -1;
    binaryLcaSecondRoom = -1;
    binaryLcaTarget = -1;
    binaryLcaStage = 0;
    binaryExpectedPathCount = 0;
    binaryPathProgress = 0;

    binaryMirrorOrderCount = 0;
    collectBinaryPostorder(binaryTree.getRoot(), binaryMirrorOrder, binaryMirrorOrderCount);
    binaryMirrorProgress = 0;
    binaryMirrorAutoUsed = false;
}

void Game::mirrorBinaryNode(int value)
{
    if (binaryTree.mirrorNode(value))
    {
        rebuildBinaryVisualTree();
        VisualNode* mirrored = findBinaryVisualNode(binaryVisualRoot, value);
        if (mirrored) mirrored->highlighted = true;
    }
}

void Game::handleBinaryGameplayRelease(Vector2i mousePosition)
{
    if (selectedAct != 1 || selectedLevel != 2 || !binaryDraggingToken)
        return;

    binaryDraggingToken = false;
    int slot = -1;
    for (int i = 0; i < 5; ++i)
    {
        float slotX = 290.f + static_cast<float>(i) * 82.f;
        if (isMouseOver(mousePosition, { slotX, 390.f }, { 70.f, 42.f }))
        {
            slot = i;
            break;
        }
    }

    if (slot >= 0 && !binarySlotFilled[slot])
    {
        binaryPlacedValues[slot] = binaryDraggedToken;
        binarySlotFilled[slot] = true;
        binaryPlacedCount++;
        searchResult = "Room token placed. Fill all five slots.";
    }
    else
    {
        searchResult = "Drop the room token into an empty slot.";
    }
    binaryDraggedToken = -1;

    if (binaryPlacedCount == 5)
    {
        int inorder[] = { 4, 2, 5, 1, 3 };
        int seen[5] = {};
        bool valid = true;
        for (int i = 0; i < 5; ++i)
        {
            bool found = false;
            for (int j = 0; j < 5; ++j)
            {
                if (binaryPlacedValues[i] == inorder[j] && !seen[j])
                {
                    seen[j] = 1;
                    found = true;
                    break;
                }
            }
            if (!found) valid = false;
        }

        if (valid)
        {
            binaryTree.buildFromPreorderInorder(binaryPlacedValues, inorder, 5);
            rebuildBinaryVisualTree();
            binaryReconstructionDone = true;
            binaryLevelSuccess = true;
            searchResult = "Tree reconstructed from the dragged preorder tokens and given inorder.";
        }
        else
        {
            registerPenalty(1, 25);
            searchResult = "A room is missing or duplicated. Remove/reset the tokens and try again.";
            binaryPlacedCount = 0;
            for (int i = 0; i < 5; ++i) binarySlotFilled[i] = false;
        }
    }
}

void Game::handleBinaryGameplayClick(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);
    if (selectedLevel == 1)
    {
        const float modeY[4] = { 165.f, 205.f, 245.f, 285.f };
        for (int mode = 0; mode < 4; ++mode)
        {
            if (isMouseOver(mousePosition, { width - 230.f, modeY[mode] }, { 190.f, 32.f }))
            {
                binaryTraversalMode = mode;
                searchResult = "Select the next room in " + string(mode == 0 ? "PREORDER" : mode == 1 ? "INORDER" : mode == 2 ? "POSTORDER" : "LEVEL-ORDER") + ".";
                return;
            }
        }

        VisualNode* selected = findClickedNode(binaryVisualRoot, mousePosition);
        if (selected)
        {
            int mode = binaryTraversalMode;
            int progress = binaryTraversalProgress[mode];
            if (progress < binaryTraversalCounts[mode] &&
                selected->value == binaryTraversalExpected[mode][progress])
            {
                selected->highlighted = true;
                binaryTraversalProgress[mode]++;
                if (binaryTraversalProgress[mode] == binaryTraversalCounts[mode])
                {
                    binaryTraversalDone[mode] = true;
                    searchResult = "Correct! " + string(mode == 0 ? "Preorder" : mode == 1 ? "Inorder" : mode == 2 ? "Postorder" : "Level-order") + " completed.";
                }
                else searchResult = "Correct room. Select the next room.";
            }
            else
            {
                clearHighlights(binaryVisualRoot);
                binaryTraversalProgress[mode] = 0;
                registerPenalty(1, 25);
                searchResult = "Wrong room for this traversal step. Start this traversal again.";
            }
        }
        binaryLevelSuccess = true;
        for (int i = 0; i < 4; ++i) if (!binaryTraversalDone[i]) binaryLevelSuccess = false;
        return;
    }

    if (selectedLevel == 2)
    {
        // Drag begins on one of the five room tokens.
        for (int i = 0; i < 5; ++i)
        {
            float tokenX = 290.f + static_cast<float>(i) * 82.f;
            if (isMouseOver(mousePosition, { tokenX, 300.f }, { 70.f, 42.f }) && !binaryDraggingToken)
            {
                int values[] = { 1, 2, 4, 5, 3 };
                if (!binarySlotFilled[i])
                {
                    binaryDraggingToken = true;
                    binaryDraggedToken = values[i];
                    binaryDragPosition = { static_cast<float>(mousePosition.x), static_cast<float>(mousePosition.y) };
                }
                return;
            }
        }
        if (isMouseOver(mousePosition, { width - 230.f, 460.f }, { 190.f, 35.f }))
        {
            binaryPlacedCount = 0;
            binaryReconstructionDone = false;
            binaryLevelSuccess = false;
            for (int i = 0; i < 5; ++i) binarySlotFilled[i] = false;
            searchResult = "Room slots cleared. Drag the tokens again.";
            return;
        }
        return;
    }

    VisualNode* selected = findClickedNode(binaryVisualRoot, mousePosition);
    if (selected && selectedLevel == 3)
    {
        binarySelectedRoom = selected->value;
        binaryInputField = 1;
        binaryHeightInput.clear();
        searchResult = "Enter the height of room " + to_string(binarySelectedRoom) + " (counting this room).";
        return;
    }

    if (selected && selectedLevel == 4)
    {
        if (binaryLcaStage == 0)
        {
            binaryLcaFirstRoom = selected->value;
            binaryLcaStage = 1;
            searchResult = "First room selected. Select the second room.";
        }
        else if (binaryLcaStage == 1)
        {
            if (selected->value == binaryLcaFirstRoom)
            {
                searchResult = "Choose two different rooms.";
                return;
            }
            binaryLcaSecondRoom = selected->value;
            binaryLcaTarget = binaryTree.LCA(binaryLcaFirstRoom, binaryLcaSecondRoom);
            binaryLcaStage = 2;
            searchResult = "Now select the LCA of " + to_string(binaryLcaFirstRoom) + " and " + to_string(binaryLcaSecondRoom) + ".";
        }
        else if (binaryLcaStage == 2)
        {
            if (selected->value == binaryLcaTarget)
            {
                binaryLcaShown = true;
                highlightNode(binaryVisualRoot, binaryLcaTarget);
                binaryLcaStage = 3;
                int firstPath[32] = {}, secondPath[32] = {}, aCount = 0, bCount = 0;
                binaryTree.pathTo(binaryLcaFirstRoom, firstPath, aCount);
                binaryTree.pathTo(binaryLcaSecondRoom, secondPath, bCount);
                binaryExpectedPathCount = 0;
                for (int i = 0; i < aCount; ++i) binaryExpectedPath[binaryExpectedPathCount++] = firstPath[i];
                int common = binaryExpectedPathCount - 1;
                while (common >= 0 && common < aCount && common < bCount && firstPath[common] == secondPath[common]) common--;
                for (int i = common + 1; i < bCount; ++i) binaryExpectedPath[binaryExpectedPathCount++] = secondPath[bCount - 1 - (i - (common + 1))];
                binaryPathProgress = 0;
                searchResult = "Correct LCA. Trace the path by selecting nodes in order.";
            }
            else
            {
                registerPenalty(1, 25);
                searchResult = "That room is not the lowest common ancestor.";
            }
        }
        else if (binaryLcaStage == 3)
        {
            if (binaryPathProgress < binaryExpectedPathCount &&
                selected->value == binaryExpectedPath[binaryPathProgress])
            {
                selected->highlighted = true;
                binaryPathProgress++;
                if (binaryPathProgress == binaryExpectedPathCount)
                {
                    binaryPathShown = true;
                    binaryLevelSuccess = true;
                    searchResult = "Path traced correctly. LCA mission complete.";
                }
                else searchResult = "Path step correct. Continue along the path.";
            }
            else
            {
                registerPenalty(1, 25);
                searchResult = "Wrong path node. Follow the unique route between the selected rooms.";
            }
        }
        return;
    }

    if (selected && selectedLevel == 5 && !binaryMirrorDone)
    {
        if (binaryMirrorProgress < binaryMirrorOrderCount &&
            selected->value == binaryMirrorOrder[binaryMirrorProgress])
        {
            mirrorBinaryNode(selected->value);
            binaryMirrorNodeDone[binaryMirrorProgress] = true;
            binaryMirrorProgress++;
            if (binaryMirrorProgress == binaryMirrorOrderCount)
            {
                binaryMirrorDone = true;
                binaryMirrored = true;
                binarySymmetryChecked = true;
                binaryLevelSuccess = !binaryTree.isSymmetric();
                searchResult = binaryLevelSuccess ? "All rooms mirrored bottom-up. The resulting tree is not symmetric." : "Mirroring complete. Check symmetry.";
            }
            else searchResult = "Correct bottom-up mirror step.";
        }
        else
        {
            registerPenalty(1, 25);
            searchResult = "Mirror the deepest rooms first (postorder), then move upward.";
        }
    }
}

string getBinaryTraversal(Node* root, int order)
{
    if (root == nullptr) return "Tree is empty.";

    string result;

    if (order == 3)
    {
        int totalNodes = countBinaryNodes(root);
        Node** nodes = new Node * [totalNodes];

        int front = 0;
        int rear = 0;

        nodes[rear++] = root;

        while (front < rear)
        {
            Node* current = nodes[front++];
            appendTraversalValue(result, current->data);

            if (current->left != nullptr)
                nodes[rear++] = current->left;

            if (current->right != nullptr)
                nodes[rear++] = current->right;
        }

        delete[] nodes;
    }
    else
    {
        buildDepthTraversal(root, order, result);
    }

    return result;
}

void appendInorder(Node* node, string& result)
{
    if (!node) return;

    appendInorder(node->left, result);

    if (!result.empty()) result += "  ";

    result += to_string(node->data);

    appendInorder(node->right, result);
}

void appendAVLInorder(AVLNode* node, string& result)
{
    if (!node) return;

    appendAVLInorder(node->left, result);

    if (!result.empty()) result += "  ";

    result += to_string(node->data);

    appendAVLInorder(node->right, result);
}

int countVisualNodes(VisualNode* node)
{
    if (node == nullptr)
    {
        return 0;
    }

    return 1 +
        countVisualNodes(node->left) +
        countVisualNodes(node->right);
}

int heapSiftDownCount(int values[], int size, int root)
{
    int swaps = 0;

    while (true)
    {
        int largest = root;
        int left = 2 * root + 1;
        int right = 2 * root + 2;

        if (left < size && values[left] > values[largest])
            largest = left;

        if (right < size && values[right] > values[largest])
            largest = right;

        if (largest == root)
            break;

        int temp = values[root];
        values[root] = values[largest];
        values[largest] = temp;

        root = largest;
        swaps++;
    }

    return swaps;
}
// Constructor
Game::Game() : sandboxHeap(20), maxHeap(10)
{
    maxHeap.insert(50);
    maxHeap.insert(30);
    maxHeap.insert(40);
    maxHeap.insert(10);
    maxHeap.insert(20);



    // ACT 1 - Binary Tree
    int binaryPre[] = { 1, 2, 4, 5, 3 };
    int binaryIn[] = { 4, 2, 5, 1, 3 };

    binaryTree.buildFromPreorderInorder(binaryPre, binaryIn, 5);

    // ACT 3 - AVL Tree
    avlTree.insert(50);
    avlTree.insert(30);
    avlTree.insert(70);
    avlTree.insert(20);
    avlTree.insert(40);
    avlTree.insert(60);
    avlTree.insert(80);

    window.create(VideoMode({ 1000u, 700u }), "Vault Heist: The Living Vault");
    window.setFramerateLimit(60);

    rebuildHeapVisualTree();

    uiFontLoaded = uiFont.openFromFile("assets/fonts/BrownieStencil.ttf");

    if (!uiFontLoaded)
    {
        cerr << "Error: Could not load BrownieStencil.ttf" << endl;
    }

    // Insert initial values into the actual BST
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    // Create visual copies of all trees
    rebuildVisualTree();
    rebuildBinaryVisualTree();
    rebuildAVLVisualTree();

    positionGameplayTree();;
    loadLeaderboard();
    settingsManager.load(settings);
    if (settings.animationSpeed == 0) animationController.setSpeed(0.5f);
    else if (settings.animationSpeed == 1) animationController.setSpeed(1.0f);
    else animationController.setSpeed(2.0f);
    // Campaign progression is intentionally session-only.
    // Every launch begins with the default unlock state from Game.h.
    campaignRandomSeed = 20261205u;
    randomGenerator.setSeed(campaignRandomSeed);
    resetSandbox();
}


int Game::calculateOptimalSteps()
{
    // ACT 1 - Number of rooms involved in the tree task.
    if (selectedAct == 1)
    {
        return countVisualNodes(binaryVisualRoot);
    }

    // ACT 2 - Number of rooms in the BST task.
    else if (selectedAct == 2)
    {
        if (selectedLevel == 5)
        {
            return 5;
        }

        return countVisualNodes(visualRoot);
    }

    // ACT 3 - Number of required operations in each AVL mission.
    else if (selectedAct == 3)
    {
        if (selectedLevel == 1)
        {
            return countVisualNodes(avlVisualRoot);
        }
        else if (selectedLevel == 2)
        {
            return 1;
        }
        else if (selectedLevel == 3)
        {
            return 2;
        }
        else if (selectedLevel == 4)
        {
            return 2;
        }
        else
        {
            return 3;
        }
    }

    // ACT 4 - Calculate the optimal heap operations by simulation.
    else if (selectedAct == 4)
    {
        int values[20] = {};
        int size = maxHeap.getSize();

        if (size > 20)
        {
            size = 20;
        }

        for (int i = 0; i < size; i++)
        {
            maxHeap.getValueAt(i, &values[i]);
        }

        int optimal = 0;

        // Levels 1 and 2: minimum swaps to build a Max Heap.
        if (selectedLevel == 1 || selectedLevel == 2)
        {
            for (int i = size / 2 - 1; i >= 0; i--)
            {
                optimal += heapSiftDownCount(values, size, i);
            }

            return (optimal > 0) ? optimal : 1;
        }

        // Level 5 also requires building the heap first.
        if (selectedLevel == 5)
        {
            for (int i = size / 2 - 1; i >= 0; i--)
            {
                optimal += heapSiftDownCount(values, size, i);
            }
        }

        // Levels 3, 4 and 5: extract every maximum.
        while (size > 1)
        {
            int temp = values[0];
            values[0] = values[size - 1];
            values[size - 1] = temp;

            optimal++; // Root-last swap

            size--;

            optimal++; // Remove last element

            optimal += heapSiftDownCount(values, size, 0);
        }

        if (size == 1)
        {
            optimal++; // Remove final element
        }

        return (optimal > 0) ? optimal : 1;
    }

    return 1;
}


void Game::resetLevelScoring()
{
    alarmSteps = 0;
    penaltyCount = 0;
    penaltyPoints = 0;
    bonusPoints = 0;

    starCap = 3;
    currentLevelStars = 0;
    currentLevelScore = 0;

    levelFailedByAlarm = false;

    optimalSteps = calculateOptimalSteps();

    if (optimalSteps < 1)
    {
        optimalSteps = 1;
    }

    // Exact formula from the project document.
    alarmCapacity = static_cast<int>(
        ceil(1.5 * optimalSteps)) + 2;

    // Keep Act 4's existing alarm checks synchronized.
    if (selectedAct == 4)
    {
        heapAlarmLimit = alarmCapacity;
    }
}


void Game::registerAlarmStep(int amount)
{
    if (levelFailedByAlarm || amount <= 0)
    {
        return;
    }

    alarmSteps += amount;

    if (alarmSteps >= alarmCapacity)
    {
        levelFailedByAlarm = true;
    }
}


void Game::registerPenalty(int additionalAlarm, int pointDeduction)
{
    penaltyCount++;

    penaltyPoints += pointDeduction;

    if (additionalAlarm < 1) additionalAlarm = 1;
    registerAlarmStep(additionalAlarm);
}


void Game::drawScoringHUD()
{
    string hud =
        "ALARM: " + to_string(alarmSteps) +
        " / " + to_string(alarmCapacity) +
        "    OPTIMAL STEPS: " + to_string(optimalSteps) +
        "    SCORE: " + to_string(playerScore);

    drawText(hud, { 270.f, 82.f }, 13);

    // Alarm meter background.
    RectangleShape background({ 200.f, 8.f });
    background.setPosition({ 760.f, 87.f });
    background.setFillColor(Color(55, 55, 65));
    window.draw(background);

    float ratio = static_cast<float>(alarmSteps) /
        static_cast<float>(alarmCapacity);

    if (ratio > 1.f)
    {
        ratio = 1.f;
    }

    RectangleShape meter({ 200.f * ratio, 8.f });
    meter.setPosition({ 760.f, 87.f });

    if (ratio < 0.6f)
    {
        meter.setFillColor(Color(60, 190, 100));
    }
    else if (ratio < 0.85f)
    {
        meter.setFillColor(Color(230, 170, 50));
    }
    else
    {
        meter.setFillColor(Color(220, 65, 65));
    }

    window.draw(meter);
}


// Main game loop
void Game::run()
{
    while (window.isOpen())
    {
        processEvents();
        update();
        render();
    }
}

Game::~Game()
{
    delete[] previousHeapState;
    deleteVisualTree(visualRoot);
    deleteHeapVisualTree(heapVisualRoot);
    deleteVisualTree(binaryVisualRoot);
    deleteVisualTree(avlVisualRoot);
}


// Process window events
void Game::processEvents()
{
    while (auto event = window.pollEvent())
    {
        // Close window
        if (event->is<Event::Closed>())
        {
            window.close();
        }

        // ---------------------------------
        // TEXT INPUT
        // ---------------------------------
        if (const auto* text = event->getIf<Event::TextEntered>())
        {
            // ENDLESS MODE numeric answer input
            if (currentScreen == ENDLESS_SCREEN && endlessActive)
            {
                if (text->unicode >= '0' && text->unicode <= '9' && endlessInput.length() < 9)
                    endlessInput.push_back(static_cast<char>(text->unicode));
                else if (text->unicode == 8 && !endlessInput.empty())
                    endlessInput.pop_back();
            }

            // SANDBOX numeric input
            if (currentScreen == SANDBOX && sandboxInputActive)
            {
                if (text->unicode >= '0' && text->unicode <= '9' && sandboxInput.length() < 9)
                    sandboxInput.push_back(static_cast<char>(text->unicode));
                else if (text->unicode == 8 && !sandboxInput.empty())
                    sandboxInput.pop_back();
            }

            // LEADERBOARD player name input
            if (currentScreen == LEADERBOARD && leaderboardNameActive)
            {
                if (text->unicode >= 32 && text->unicode <= 126 && leaderboardName.length() < 16)
                    leaderboardName.push_back(static_cast<char>(text->unicode));
                else if (text->unicode == 8 && !leaderboardName.empty())
                    leaderboardName.pop_back();
            }

            // ACT 1 - dedicated answer fields (kept separate from other Acts)
            if (currentScreen == GAMEPLAY && selectedAct == 1 && binaryInputField != 0)
            {
                string* activeInput = nullptr;
                if (selectedLevel == 2) activeInput = &binaryAnswerInput;
                else if (selectedLevel == 3 && binaryInputField == 1) activeInput = &binaryHeightInput;
                else if (selectedLevel == 3 && binaryInputField == 2) activeInput = &binaryDiameterInput;
                else if (selectedLevel == 4 && binaryInputField == 1) activeInput = &binaryLcaInput;
                else if (selectedLevel == 4 && binaryInputField == 2) activeInput = &binaryPathInput;
                else if (selectedLevel == 5 && !binaryMirrorDone) activeInput = &binaryMirrorInput;

                if (activeInput != nullptr)
                {
                    if (text->unicode >= '0' && text->unicode <= '9' && activeInput->length() < 12)
                        activeInput->push_back(static_cast<char>(text->unicode));
                    else if (text->unicode == 8 && !activeInput->empty())
                        activeInput->pop_back();
                }
            }
            // MAX HEAP INPUT - ACT 4
            if (currentScreen == GAMEPLAY &&
                selectedAct == 4 && heapInputActive)
            {
                if (text->unicode >= '0' && text->unicode <= '9')
                {
                    heapInput += static_cast<char>(text->unicode);
                }
                else if (text->unicode == 8 && !heapInput.empty())
                {
                    heapInput.pop_back();
                }
            }

            // RANGE INPUT - ACT 2, LEVEL 4
            else if (currentScreen == GAMEPLAY &&
                selectedAct == 2 &&
                (rangeLowInputActive || rangeHighInputActive))
            {
                if (text->unicode >= '0' && text->unicode <= '9')
                {
                    if (rangeLowInputActive && rangeLowInput.length() < 9)
                    {
                        rangeLowInput += static_cast<char>(text->unicode);
                    }
                    else if (rangeHighInputActive && rangeHighInput.length() < 9)
                    {
                        rangeHighInput += static_cast<char>(text->unicode);
                    }
                }
                else if (text->unicode == 8)
                {
                    if (rangeLowInputActive && !rangeLowInput.empty())
                    {
                        rangeLowInput.pop_back();
                    }
                    else if (rangeHighInputActive && !rangeHighInput.empty())
                    {
                        rangeHighInput.pop_back();
                    }
                }
            }

            // NORMAL SEARCH / VALUE INPUT
            else if (currentScreen == GAMEPLAY && searchInputActive)
            {
                if (text->unicode >= '0' && text->unicode <= '9')
                {
                    if (searchInput.length() < 9)
                    {
                        searchInput += static_cast<char>(text->unicode);
                    }
                }
                else if (text->unicode == 8 && !searchInput.empty())
                {
                    searchInput.pop_back();
                }
            }
        }

        // ---------------------------------
        // WINDOW RESIZE
        // ---------------------------------
        if (const auto* resized = event->getIf<Event::Resized>())
        {
            float width = static_cast<float>(resized->size.x);
            float height = static_cast<float>(resized->size.y);

            window.setView(View(FloatRect({ 0.f, 0.f }, { width, height })));

            if (currentScreen == GAMEPLAY)
            {
                if (selectedAct == 1)
                {
                    rebuildBinaryVisualTree();
                }
                else if (selectedAct == 2)
                {
                    positionGameplayTree();
                }
                else if (selectedAct == 3)
                {
                    rebuildAVLVisualTree();
                }
                else if (selectedAct == 4)
                {
                    rebuildHeapVisualTree();
                }
            }
            else
            {
                layoutEngine.calculatePositions(visualRoot, width);
            }
        }

        // ---------------------------------
        // MOUSE CLICK
        // ---------------------------------
        if (const auto* mouse = event->getIf<Event::MouseButtonPressed>())
        {
            if (mouse->button == Mouse::Button::Left)
            {
                if (currentScreen == GAMEPLAY && selectedAct == 1 && selectedLevel == 2)
                {
                    float w = static_cast<float>(window.getSize().x);
                    if (isMouseOver(mouse->position, { w - 230.f, 460.f }, { 190.f, 35.f }))
                        handleBinaryGameplayClick(mouse->position);
                    else
                        handleBinaryGameplayClick(mouse->position);
                }
                else if (currentScreen == GAMEPLAY && selectedAct == 1)
                    handleBinaryGameplayClick(mouse->position);
                else
                    handleMouseClick(mouse->position);
            }
        }

        if (const auto* moved = event->getIf<Event::MouseMoved>())
        {
            if (binaryDraggingToken)
                binaryDragPosition = { static_cast<float>(moved->position.x), static_cast<float>(moved->position.y) };
        }

        if (const auto* released = event->getIf<Event::MouseButtonReleased>())
        {
            if (released->button == Mouse::Button::Left && binaryDraggingToken)
                handleBinaryGameplayRelease(released->position);
        }

        // ---------------------------------
        // KEYBOARD INPUT
        // ---------------------------------
        if (currentScreen == GAMEPLAY)
        {
            if (const auto* key = event->getIf<Event::KeyPressed>())
            {

                if (selectedAct == 4)
                {
                    if (key->code == Keyboard::Key::Space)
                    {
                        heapPlaybackMode = true;

                        animationController.togglePlayPause();

                        rebuildHeapVisualTree();
                    }
                    else if (key->code == Keyboard::Key::Right)
                    {
                        heapPlaybackMode = true;

                        animationController.stepForward();

                        rebuildHeapVisualTree();
                    }
                    else if (key->code == Keyboard::Key::Equal)
                    {
                        animationController.setSpeed(
                            animationController.getSpeed() + 0.25f);
                    }
                    else if (key->code == Keyboard::Key::Hyphen)
                    {
                        animationController.setSpeed(
                            animationController.getSpeed() - 0.25f);
                    }
                    else if (key->code == Keyboard::Key::R)
                    {
                        replayHeapLevel();
                    }
                }


                // Existing BST search control
                if (key->code == Keyboard::Key::Enter)
                {
                    if (selectedAct == 2 &&
                        selectedLevel == 1 &&
                        searchInputActive)
                    {
                        searchInputActive = false;
                        startBSTSearch();
                    }
                }
            }
        }
    }
}

void Game::update()
{
    float deltaTime = animationClock.restart().asSeconds();

    if (currentScreen == GAMEPLAY && selectedAct == 4)
    {
        if (settings.animationsEnabled)
        {
            animationController.update(deltaTime);
        }
        else if (heapPlaybackMode && !animationController.isFinished())
        {
            while (!animationController.isFinished())
                animationController.stepForward();
        }

        if (heapPlaybackMode &&
            heapDisplayedAnimationIndex !=
            animationController.getCurrentIndex())
        {
            rebuildHeapVisualTree();
        }
    }

    if (currentScreen == ENDLESS_SCREEN && endlessActive)
    {
        endlessElapsed += deltaTime;
        endlessOperationTimer += deltaTime;

        if (endlessOperationTimer >= endlessOperationInterval)
        {
            endlessAlarm++;
            endlessMessage = "Time expired. Alarm " + to_string(endlessAlarm) + " / 5.";
            endlessInput.clear();

            if (endlessAlarm >= 5)
                stopEndlessMode();
            else
                createEndlessChallenge();
        }

        endlessOperationInterval = 7.f - (endlessElapsed / 35.f);
        if (endlessOperationInterval < 2.f)
            endlessOperationInterval = 2.f;
    }
    if (currentScreen == GAMEPLAY && levelFailedByAlarm)
    {
        currentScreen = RESULT_SCREEN;
    }
}

// Render current screen
void Game::render()
{
    // Load the decorative background image once.
    // Place the image at: assets/images/game_background.jpeg
    static Texture backgroundTexture;
    static bool backgroundLoadAttempted = false;
    static bool backgroundLoaded = false;

    if (!backgroundLoadAttempted)
    {
        backgroundLoadAttempted = true;
        backgroundLoaded = backgroundTexture.loadFromFile("assets/images/background2-d1.jpeg");
        if (!backgroundLoaded)
            backgroundLoaded = backgroundTexture.loadFromFile("assets/images/game_background.jpeg");
    }

    window.clear(Color(18, 22, 35));

    // Draw the image first so all game screens and controls appear above it.
    if (backgroundLoaded)
    {
        Sprite background(backgroundTexture);

        Vector2u windowSize = window.getSize();
        Vector2u imageSize = backgroundTexture.getSize();

        if (imageSize.x > 0 && imageSize.y > 0)
        {
            background.setScale({
                static_cast<float>(windowSize.x) / imageSize.x,
                static_cast<float>(windowSize.y) / imageSize.y
                });

            window.draw(background);

            // A subtle dark tint keeps the existing white game text readable.
            RectangleShape backgroundTint({
                static_cast<float>(windowSize.x),
                static_cast<float>(windowSize.y)
                });
            backgroundTint.setFillColor(Color(18, 22, 35, static_cast<unsigned char>(settings.backgroundDim)));
            window.draw(backgroundTint);
        }
    }

    if (currentScreen == MAIN_MENU)
    {
        drawMainMenu();
    }
    else if (currentScreen == SETTINGS_SCREEN)
    {
        drawSettings();
    }
    else if (currentScreen == ENDLESS_SCREEN)
    {
        drawEndlessMode();
    }
    else if (currentScreen == CAMPAIGN_MAP)
    {
        drawCampaignMap();
    }
    else if (currentScreen == LEVEL_SELECT)
    {
        drawLevelSelect();
    }
    else if (currentScreen == LEVEL_INTRO)
    {
        drawLevelIntro();
    }
    else if (currentScreen == GAMEPLAY)
    {
        if (selectedAct == 1)
        {
            drawBinaryGameplay();
        }
        else if (selectedAct == 2)
        {
            drawGameplay();
        }
        else if (selectedAct == 3)
        {
            drawAVLGameplay();
        }
        else if (selectedAct == 4)
        {
            drawHeapGameplay();
        }

        drawScoringHUD();
    }
    else if (currentScreen == RESULT_SCREEN)
    {
        drawResultScreen();
    }
    else if (currentScreen == SANDBOX)
    {
        drawSandbox();
    }
    else if (currentScreen == LEADERBOARD)
    {
        drawLeaderboard();
    }
    window.display();
}



// Handle mouse clicks
void Game::handleMouseClick(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);
    float centerX = width / 2.f;

    if (currentScreen == MAIN_MENU)
    {
        if (isMouseOver(mousePosition, { centerX - 150.f, 225.f }, { 300.f, 48.f }))
        {
            currentScreen = CAMPAIGN_MAP;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 345.f }, { 300.f, 48.f }))
        {
            resetSandbox();
            currentScreen = SANDBOX;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 285.f }, { 300.f, 48.f }))
        {
            startEndlessMode();
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 405.f }, { 300.f, 48.f }))
        {
            leaderboardNameActive = false;
            leaderboardMessage = "Complete campaign levels to earn points.";
            currentScreen = LEADERBOARD;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 465.f }, { 300.f, 48.f }))
        {
            currentScreen = SETTINGS_SCREEN;
        }
    }
    else if (currentScreen == SETTINGS_SCREEN)
    {
        if (isMouseOver(mousePosition, { centerX - 150.f, 220.f }, { 300.f, 55.f }))
        {
            settings.animationsEnabled = !settings.animationsEnabled;
            if (!settings.animationsEnabled)
                animationController.pause();
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 295.f }, { 300.f, 55.f }))
        {
            settings.hintsEnabled = !settings.hintsEnabled;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 370.f }, { 300.f, 55.f }))
        {
            settings.animationSpeed = (settings.animationSpeed + 1) % 3;
            if (settings.animationSpeed == 0) animationController.setSpeed(0.5f);
            else if (settings.animationSpeed == 1) animationController.setSpeed(1.0f);
            else animationController.setSpeed(2.0f);
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 445.f }, { 300.f, 55.f }))
        {
            settings.backgroundDim = settings.backgroundDim >= 200 ? 70 : settings.backgroundDim + 40;
        }
        else if (isMouseOver(mousePosition, { 30.f, 600.f }, { 150.f, 50.f }))
        {
            settingsManager.save(settings);
            currentScreen = MAIN_MENU;
        }

        settingsManager.save(settings);
    }
    else if (currentScreen == ENDLESS_SCREEN)
    {
        if (isMouseOver(mousePosition, { 30.f, 630.f }, { 190.f, 42.f }))
        {
            stopEndlessMode();
            currentScreen = MAIN_MENU;
        }
        else if (isMouseOver(mousePosition, { 285.f, 585.f }, { 190.f, 45.f }))
        {
            submitEndlessAnswer(true);
        }
        else if (isMouseOver(mousePosition, { 495.f, 585.f }, { 205.f, 45.f }))
        {
            submitEndlessAnswer(false);
        }
    }
    else if (currentScreen == CAMPAIGN_MAP)
    {
        if (isMouseOver(mousePosition, { centerX - 150.f, 210.f }, { 300.f, 60.f })
            && actUnlocked[0])
        {
            selectedAct = 1;
            currentScreen = LEVEL_SELECT;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 290.f }, { 300.f, 60.f })
            && actUnlocked[1])
        {
            selectedAct = 2;
            currentScreen = LEVEL_SELECT;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 370.f }, { 300.f, 60.f })
            && actUnlocked[2])
        {
            selectedAct = 3;
            currentScreen = LEVEL_SELECT;
        }
        else if (isMouseOver(mousePosition, { centerX - 150.f, 450.f }, { 300.f, 60.f })
            && actUnlocked[3])
        {
            selectedAct = 4;
            currentScreen = LEVEL_SELECT;
        }
        else if (isMouseOver(mousePosition, { 30.f, 600.f }, { 150.f, 50.f }))
        {
            currentScreen = MAIN_MENU;
        }
    }

    else if (currentScreen == LEVEL_SELECT)
    {
        int actIndex = selectedAct - 1;

        if (isMouseOver(mousePosition, { centerX - 180.f, 230.f }, { 110.f, 65.f })
            && levelUnlocked[actIndex][0])
        {
            selectedLevel = 1;
            currentLevelDefinitionLoaded = levelRepository.load(selectedAct, selectedLevel, currentLevelDefinition);
            if (currentLevelDefinitionLoaded)
            {
                campaignRandomSeed = currentLevelDefinition.seed;
                randomGenerator.setSeed(campaignRandomSeed);
            }
            currentScreen = LEVEL_INTRO;
        }
        else if (isMouseOver(mousePosition, { centerX - 55.f, 230.f }, { 110.f, 65.f })
            && levelUnlocked[actIndex][1])
        {
            selectedLevel = 2;
            currentLevelDefinitionLoaded = levelRepository.load(selectedAct, selectedLevel, currentLevelDefinition);
            if (currentLevelDefinitionLoaded)
            {
                campaignRandomSeed = currentLevelDefinition.seed;
                randomGenerator.setSeed(campaignRandomSeed);
            }
            currentScreen = LEVEL_INTRO;
        }
        else if (isMouseOver(mousePosition, { centerX + 70.f, 230.f }, { 110.f, 65.f })
            && levelUnlocked[actIndex][2])
        {
            selectedLevel = 3;
            currentLevelDefinitionLoaded = levelRepository.load(selectedAct, selectedLevel, currentLevelDefinition);
            if (currentLevelDefinitionLoaded)
            {
                campaignRandomSeed = currentLevelDefinition.seed;
                randomGenerator.setSeed(campaignRandomSeed);
            }
            currentScreen = LEVEL_INTRO;
        }
        else if (isMouseOver(mousePosition, { centerX - 180.f, 320.f }, { 110.f, 65.f })
            && levelUnlocked[actIndex][3])
        {
            selectedLevel = 4;
            currentLevelDefinitionLoaded = levelRepository.load(selectedAct, selectedLevel, currentLevelDefinition);
            if (currentLevelDefinitionLoaded)
            {
                campaignRandomSeed = currentLevelDefinition.seed;
                randomGenerator.setSeed(campaignRandomSeed);
            }
            currentScreen = LEVEL_INTRO;
        }
        else if (isMouseOver(mousePosition, { centerX - 55.f, 320.f }, { 110.f, 65.f })
            && levelUnlocked[actIndex][4])
        {
            selectedLevel = 5;
            currentLevelDefinitionLoaded = levelRepository.load(selectedAct, selectedLevel, currentLevelDefinition);
            if (currentLevelDefinitionLoaded)
            {
                campaignRandomSeed = currentLevelDefinition.seed;
                randomGenerator.setSeed(campaignRandomSeed);
            }
            currentScreen = LEVEL_INTRO;
        }
        else if (isMouseOver(mousePosition, { 30.f, 600.f }, { 150.f, 50.f }))
        {
            currentScreen = CAMPAIGN_MAP;
        }
    }

    else if (currentScreen == LEVEL_INTRO)
    {
        // Start Level button
        if (isMouseOver(mousePosition, { centerX - 150.f, 450.f }, { 300.f, 60.f }))
        {
            currentScreen = GAMEPLAY;
            hintMessage.clear();

            if (selectedAct == 2)
            {
                searchInputActive = false;
                searchInput = "";
                searchResult = "";

                rangeLowInput = "";
                rangeHighInput = "";
                rangeLowInputActive = false;
                rangeHighInputActive = false;

                bstLevelSuccess = false;
                bstSearchStarted = false;
                bstSearchTarget = -1;
                bstCurrentNode = nullptr;
                bstComparisons = 0;
                bstSearchPathLength = 0;

                // Start with an empty BST
                bst.clear();

                // Level 5 is a manual construction challenge. Other levels
                // load their starting BST values from the matching JSON file.
                if (selectedLevel != 5)
                {
                    if (currentLevelDefinitionLoaded && currentLevelDefinition.initialCount > 0)
                    {
                        for (int i = 0; i < currentLevelDefinition.initialCount; ++i)
                            bst.insert(currentLevelDefinition.initialValues[i]);
                    }
                    else
                    {
                        bst.insert(50);
                        bst.insert(30);
                        bst.insert(70);
                        bst.insert(20);
                        bst.insert(40);
                        bst.insert(60);
                        bst.insert(80);
                    }
                }

                // Reset Level 3 deletion progress
                bstLeafDeleted = false;
                bstOneChildDeleted = false;
                bstTwoChildrenDeleted = false;

                // Reset Level 5 insertion progress
                // Reset Level 5 progress
                bstLevel5NextValue = 0;
                bstLevel5BuildComplete = false;
                bstLevel5SearchComplete = false;

                resetBSTInsertion();

                rebuildVisualTree();
                clearHighlights(visualRoot);
                positionGameplayTree();
            }

            else if (selectedAct == 4)
            {
                selectedHeapIndex = -1;
                heapInput = "";
                heapResult = "";
                heapInputActive = false;
                heapEventCount = 0;
                canUndo = false;

                loadHeapLevel();
            }
            else if (selectedAct == 1)
            {
                binaryLevelSuccess = false;
                binaryHeightShown = false;
                binaryDiameterShown = false;
                binaryLcaShown = false;
                binaryPathShown = false;
                binaryMirrorDone = false;
                binarySymmetryChecked = false;
                binaryInputField = 0;
                binaryUsePostorder = false;
                binaryAnswerInput.clear();
                binaryHeightInput.clear();
                binaryDiameterInput.clear();
                binaryLcaInput.clear();
                binaryPathInput.clear();
                binaryMirrorInput.clear();
                binaryMirrored = false;

                int defaultPre[] = { 1, 2, 4, 5, 3 };
                int defaultIn[] = { 4, 2, 5, 1, 3 };
                if (currentLevelDefinitionLoaded &&
                    currentLevelDefinition.initialCount > 0 &&
                    currentLevelDefinition.initialCount == currentLevelDefinition.secondaryCount)
                {
                    binaryTree.buildFromPreorderInorder(
                        currentLevelDefinition.initialValues,
                        currentLevelDefinition.secondaryValues,
                        currentLevelDefinition.initialCount);
                }
                else
                {
                    binaryTree.buildFromPreorderInorder(defaultPre, defaultIn, 5);
                }
                searchResult = "";
                searchInput = "";
                searchInputActive = false;
                rebuildBinaryVisualTree();
                initializeBinaryInteraction();
            }
            else if (selectedAct == 3)
            {
                searchInputActive = false;
                searchInput = "";
                searchResult = "";
                avlLevelSuccess = false;
                avlBalanceFactorChecked = false;
                avlBalanceVerified = false;
                avlSingleRotationDone = false;
                avlLRDone = false;
                avlRLDone = false;
                avlInsertDone = false;
                avlInsertedValue = -1;
                avlDeleteDone = false;
                avlKthDone = false;
                avlRankDone = false;
                avlRangeDone = false;
                avlTree.reset();

                if (currentLevelDefinitionLoaded)
                {
                    for (int i = 0; i < currentLevelDefinition.initialCount; ++i)
                        avlTree.insert(currentLevelDefinition.initialValues[i]);
                }
                else if (selectedLevel == 2)
                {
                    avlTree.insert(30); avlTree.insert(20);
                    avlTree.insert(40); avlTree.insert(50);
                }
                else if (selectedLevel == 3)
                {
                    // The double-rotation challenge builds its own LR/RL example on demand.
                }
                else if (selectedLevel == 4)
                {
                    avlTree.insert(30); avlTree.insert(20);
                    avlTree.insert(40);
                }
                else
                {
                    avlTree.insert(50); avlTree.insert(30);
                    avlTree.insert(70); avlTree.insert(20);
                    avlTree.insert(40); avlTree.insert(60);
                    avlTree.insert(80);
                }
                avlTree.clearLastRotation();
                clearHighlights(avlVisualRoot);
                rebuildAVLVisualTree();
            }

            // Start fresh scoring for this level.
            resetLevelScoring();

            if (selectedAct == 4)
            {
                heapAlarmLimit = alarmCapacity;
            }
        }

        // Back button
        else if (isMouseOver(mousePosition, { 30.f, 600.f }, { 150.f, 50.f }))
        {
            currentScreen = LEVEL_SELECT;
        }
    }

    else if (currentScreen == GAMEPLAY)
    {
        if (selectedAct == 4)
        {
            // COMPLETE LEVEL
            if (isMouseOver(mousePosition, { 800.f, 620.f }, { 170.f, 50.f }))
            {
                if (heapLevelSuccess)
                {
                    heapLevelSuccess = false;
                    completeCurrentLevel();
                }
            }

            // BACK
            else if (isMouseOver(mousePosition, { 30.f, 620.f }, { 150.f, 50.f }))
            {
                currentScreen = LEVEL_INTRO;
            }

            // REMOVE LAST AFTER ROOT-LAST SWAP
            else if ((selectedLevel == 3 || selectedLevel == 4) &&
                !heapLevelFailed &&
                heapAwaitingRemove &&
                isMouseOver(mousePosition, { 760.f, 230.f }, { 200.f, 40.f }))

            {
                saveHeapState();

                int removedValue;

                if (maxHeap.removeLast(&removedValue))
                {
                    heapSteps++;

                    heapAwaitingRemove = false;
                    heapNeedsHeapify = !maxHeap.isMaxHeap();

                    rebuildHeapVisualTree();

                    addHeapEvent("EXTRACT_MAX");

                    if (selectedLevel == 4 && heapSteps > heapAlarmLimit)
                    {
                        heapLevelFailed = true;
                        heapResult = "Alarm triggered! Undo, replay, or reset.";
                    }
                    else
                    {
                        heapResult = "Maximum moved out of the heap!";

                        if (maxHeap.getSize() == 0)
                        {
                            heapLevelSuccess = true;
                            heapResult = "All maxima extracted!";
                        }
                    }
                }
            }

            // REMOVE LAST DURING HEAP SORT
            else if (selectedLevel == 5 &&
                heapAwaitingRemove &&
                isMouseOver(mousePosition, { 760.f, 230.f }, { 200.f, 40.f }))
            {
                saveHeapState();

                int removedValue;

                if (maxHeap.removeLast(&removedValue))
                {
                    heapExtractedValues[heapExtractedCount] = removedValue;
                    heapExtractedCount++;

                    heapAwaitingRemove = false;
                    heapNeedsHeapify = !maxHeap.isMaxHeap();

                    rebuildHeapVisualTree();

                    heapResult = "Maximum moved to sorted section!";
                    addHeapEvent("SORTED_ELEMENT");

                    if (maxHeap.getSize() == 0)
                    {
                        heapLevelSuccess = true;
                        heapResult = "Heap Sort completed!";
                    }
                }
            }

            // UNDO
            else if (isMouseOver(mousePosition, { 760.f, 310.f }, { 95.f, 40.f }))
            {
                undoHeapOperation();
                addHeapEvent("UNDO");
            }

            // REPLAY
            else if (isMouseOver(mousePosition, { 865.f, 310.f }, { 95.f, 40.f }))
            {
                replayHeapLevel();
                addHeapEvent("REPLAY");
            }

            // RESET
            else if (isMouseOver(mousePosition, { 760.f, 535.f }, { 200.f, 40.f }))
            {
                loadHeapLevel();
            }

            // Do not allow heap selections while viewing recorded playback.
            else if (heapPlaybackMode)
            {
                return;
            }

            // ARRAY SELECTION AND MANUAL SWAPPING
            else
            {
                if (heapLevelSuccess || heapLevelFailed || heapAwaitingRemove)
                {
                    return;
                }

                int totalElements = maxHeap.getSize();

                if (totalElements <= 0)
                {
                    return;
                }

                float cellWidth = 70.f;
                float gap = 10.f;

                float totalWidth = totalElements * cellWidth +
                    (totalElements - 1) * gap;

                float startX = (window.getSize().x - totalWidth) / 2.f;

                int clickedIndex = -1;

                for (int i = 0; i < totalElements; i++)
                {
                    float x = startX + i * (cellWidth + gap);

                    if (isMouseOver(mousePosition,
                        { x, 505.f }, { cellWidth, 55.f }))
                    {
                        clickedIndex = i;
                        break;
                    }
                }

                if (clickedIndex == -1)
                {
                    heapFirstSelected = -1;
                    selectedHeapIndex = -1;
                    clearHighlights(heapVisualRoot);
                    return;
                }

                // FINAL ELEMENT: EXTRACT IT WITH ONE CLICK
                if (totalElements == 1 &&
                    clickedIndex == 0 &&
                    (selectedLevel == 3 ||
                        selectedLevel == 4 ||
                        selectedLevel == 5))
                {
                    saveHeapState();

                    int removedValue;

                    if (maxHeap.removeLast(&removedValue))
                    {
                        heapExtractedValues[heapExtractedCount] = removedValue;
                        heapExtractedCount++;

                        if (selectedLevel == 3 || selectedLevel == 4)
                        {
                            heapSteps++;
                        }

                        if (selectedLevel == 4 && heapSteps > heapAlarmLimit)
                        {
                            heapLevelFailed = true;
                            heapLevelSuccess = false;
                            heapResult = "Alarm triggered! Undo, replay, or reset.";
                        }
                        else
                        {
                            heapLevelSuccess = true;
                        }

                        heapAwaitingRemove = false;
                        heapNeedsHeapify = false;
                        heapFirstSelected = -1;
                        selectedHeapIndex = -1;

                        rebuildHeapVisualTree();

                        if (selectedLevel == 5)
                        {
                            heapResult = "Heap Sort completed!";
                            addHeapEvent("SORTED_ELEMENT");
                        }
                        else if (!heapLevelFailed)
                        {
                            heapResult = "All maxima extracted!";
                            addHeapEvent("EXTRACT_MAX");
                        }
                    }

                    return;
                }

                // FIRST SELECTION
                if (heapFirstSelected == -1)
                {
                    heapFirstSelected = clickedIndex;
                    selectedHeapIndex = clickedIndex;

                    clearHighlights(heapVisualRoot);
                    highlightHeapNode(heapVisualRoot, clickedIndex);

                    heapResult = "Select the second position.";
                    return;
                }

                // SECOND SELECTION
                int first = heapFirstSelected;
                int second = clickedIndex;

                heapFirstSelected = -1;
                selectedHeapIndex = -1;

                clearHighlights(heapVisualRoot);

                if (first == second)
                {
                    registerPenalty(1, 0);
                    heapResult = "Choose two different positions.";
                    return;
                }

                // LEVEL 1 AND 2: BUILD OR REPAIR THROUGH SWAPS
                if (selectedLevel == 1 || selectedLevel == 2)
                {
                    saveHeapState();

                    maxHeap.swapElements(first, second);
                    rebuildHeapVisualTree();

                    if (maxHeap.isMaxHeap())
                    {
                        heapLevelSuccess = true;
                        heapResult = "Correct! Max Heap property satisfied.";
                    }
                    else
                    {
                        heapResult = "Swap completed. Keep repairing the heap.";
                    }

                    addHeapEvent("MANUAL_SWAP");
                }

                // LEVEL 5: BUILD THE INITIAL MAX HEAP MANUALLY
                else if (selectedLevel == 5 && heapSortBuilding)
                {
                    saveHeapState();

                    maxHeap.swapElements(first, second);
                    rebuildHeapVisualTree();

                    if (maxHeap.isMaxHeap())
                    {
                        heapSortBuilding = false;
                        heapResult = "Max Heap built! Start Heap Sort.";
                    }
                    else
                    {
                        heapResult = "Swap completed. Continue building the heap.";
                    }

                    addHeapEvent("MANUAL_SWAP");
                }

                // LEVEL 3, 4 AND 5: MANUAL HEAPIFY
                else if (heapNeedsHeapify)
                {
                    int parent = (first < second) ? first : second;
                    int child = (first > second) ? first : second;

                    if (child != 2 * parent + 1 &&
                        child != 2 * parent + 2)
                    {
                        registerPenalty(1, 0);
                        heapResult = "Select a parent and its child.";
                        return;
                    }

                    int parentValue;
                    int childValue;

                    maxHeap.getValueAt(parent, &parentValue);
                    maxHeap.getValueAt(child, &childValue);

                    if (childValue <= parentValue)
                    {
                        registerPenalty(1, 0);
                        heapResult = "The child must be larger than its parent.";
                        return;
                    }

                    int sibling = (child == 2 * parent + 1)
                        ? child + 1 : child - 1;

                    if (sibling < totalElements)
                    {
                        int siblingValue;
                        maxHeap.getValueAt(sibling, &siblingValue);

                        if (siblingValue > childValue)
                        {
                            registerPenalty(1, 0);
                            heapResult = "Choose the larger child.";
                            return;
                        }
                    }

                    saveHeapState();

                    maxHeap.swapElements(parent, child);

                    if (selectedLevel == 4)
                    {
                        heapSteps++;

                        if (heapSteps > heapAlarmLimit)
                        {
                            heapLevelFailed = true;
                            heapResult = "Alarm triggered! Undo, replay, or reset.";
                        }
                    }

                    rebuildHeapVisualTree();

                    if (heapLevelFailed)
                    {
                        // Alarm triggered. Do not continue heap repair.
                    }
                    else if (maxHeap.isMaxHeap())
                    {
                        heapNeedsHeapify = false;
                        heapResult = "Heap repaired! Extract the next maximum.";
                    }
                    else
                    {
                        heapResult = "Good swap. Continue repairing the heap.";
                    }

                    addHeapEvent("HEAPIFY_SWAP");
                }

                // LEVEL 3, 4 AND 5: SWAP ROOT WITH LAST
                else
                {
                    int last = totalElements - 1;

                    if (!((first == 0 && second == last) ||
                        (first == last && second == 0)))
                    {
                        registerPenalty(1, 0);
                        heapResult = "Select the ROOT and LAST position.";
                        return;
                    }

                    saveHeapState();

                    maxHeap.swapElements(0, last);

                    if (selectedLevel == 4)
                    {
                        heapSteps++;

                        if (heapSteps > heapAlarmLimit)
                        {
                            heapLevelFailed = true;
                            heapResult = "Alarm triggered! Undo, replay, or reset.";
                        }
                    }

                    heapAwaitingRemove = true;

                    rebuildHeapVisualTree();

                    heapResult = "Correct! Now remove the last position.";
                    addHeapEvent("ROOT_LAST_SWAP");
                }
            }
        }


        else if (selectedAct == 2)
        {
            // COMPLETE LEVEL
            if (isMouseOver(mousePosition, { 800.f, 620.f }, { 170.f, 50.f }))
            {
                if (bstLevelSuccess)
                {
                    bstLevelSuccess = false;
                    completeCurrentLevel();
                }
            }

            // BACK BUTTON
            else if (isMouseOver(mousePosition, { 30.f, 620.f }, { 150.f, 50.f }))
            {
                searchInputActive = false;
                rangeLowInputActive = false;
                rangeHighInputActive = false;

                currentScreen = LEVEL_INTRO;
            }

            // RESET BUTTON
            // RESET BUTTON
            else if (isMouseOver(mousePosition, { 600.f, 620.f }, { 150.f, 50.f }))
            {
                // LEVEL 2 - STASH LOOT
                if (selectedLevel == 2)
                {
                    resetBSTInsertion();
                }

                // LEVEL 4 - RANGE RAID
                else if (selectedLevel == 4)
                {
                    resetRangeRaid();
                }


                // LEVEL 5 - THE LAZY ARCHITECT
                else if (selectedLevel == 5)
                {
                    bst.clear();

                    bstLevel5NextValue = 0;
                    bstLevel5BuildComplete = false;
                    bstLevel5SearchComplete = false;

                    bstSearchStarted = false;
                    bstSearchTarget = -1;
                    bstCurrentNode = nullptr;
                    bstComparisons = 0;
                    bstSearchPathLength = 0;

                    resetBSTInsertion();

                    rebuildVisualTree();
                    positionGameplayTree();
                }

                // OTHER BST LEVELS
                else
                {
                    searchInput = "";
                    searchResult = "";
                    searchInputActive = false;

                    rangeLowInput = "";
                    rangeHighInput = "";
                    rangeLowInputActive = false;
                    rangeHighInputActive = false;

                    bstLevelSuccess = false;
                    bstSearchStarted = false;
                    bstSearchTarget = -1;
                    bstCurrentNode = nullptr;
                    bstComparisons = 0;
                    bstSearchPathLength = 0;

                    clearHighlights(visualRoot);
                }
            }

            // LEVEL 1 - SEARCH HEIST
            else if (selectedLevel == 1)
            {
                handleBSTLevel1Click(mousePosition);
            }

            // LEVEL 2 - STASH LOOT
            else if (selectedLevel == 2)
            {
                handleBSTLevel2Click(mousePosition);
            }

            // LEVEL 3 - STEAL AND COLLAPSE
            else if (selectedLevel == 3)
            {
                handleBSTLevel3Click(mousePosition);
            }

            // LEVEL 4 - RANGE RAID
            else if (selectedLevel == 4)
            {
                handleBSTLevel4Click(mousePosition);
            }

            // LEVEL 5 - THE LAZY ARCHITECT
            else if (selectedLevel == 5)
            {
                handleBSTLevel5Click(mousePosition);
            }
        }

        else if (selectedAct == 1)
        {
            if (isMouseOver(mousePosition, { 800.f, 620.f }, { 170.f, 50.f }))
            {
                if (binaryLevelSuccess)
                {
                    binaryLevelSuccess = false;
                    completeCurrentLevel();
                }
            }
            else if (isMouseOver(mousePosition, { 30.f, 620.f }, { 150.f, 50.f }))
            {
                binaryInputField = 0;
                currentScreen = LEVEL_INTRO;
            }
            else if (selectedLevel == 1)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 190.f }, { 190.f, 38.f }))
                {
                    binaryLevelSuccess = true; searchResult = "Correct! Preorder: 1 - 2 - 4 - 5 - 3";
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 240.f }, { 190.f, 38.f }) ||
                    isMouseOver(mousePosition, { width - 230.f, 290.f }, { 190.f, 38.f }) ||
                    isMouseOver(mousePosition, { width - 230.f, 340.f }, { 190.f, 38.f }))
                {
                    binaryLevelSuccess = false;
                    registerPenalty(1, 25);
                    searchResult = "Incorrect. Preorder is Root, Left, Right.";
                }
            }
            else if (selectedLevel == 2)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 175.f }, { 190.f, 35.f }))
                {
                    binaryUsePostorder = !binaryUsePostorder;
                    binaryAnswerInput.clear(); binaryInputField = 0;
                    searchResult = binaryUsePostorder ? "Enter POSTORDER, using the given inorder." : "Enter PREORDER, using the given inorder.";
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 220.f }, { 190.f, 38.f }))
                    binaryInputField = 1;
                else if (isMouseOver(mousePosition, { width - 230.f, 270.f }, { 190.f, 38.f }))
                {
                    binaryInputField = 0;
                    int in[] = { 4, 2, 5, 1, 3 };
                    if (!binaryUsePostorder && binaryAnswerInput == "12453")
                    {
                        int pre[] = { 1, 2, 4, 5, 3 };
                        binaryTree.buildFromPreorderInorder(pre, in, 5);
                        rebuildBinaryVisualTree(); binaryLevelSuccess = true;
                        searchResult = "Correct! Tree reconstructed from Preorder + Inorder.";
                    }
                    else if (binaryUsePostorder && binaryAnswerInput == "45231")
                    {
                        int post[] = { 4, 5, 2, 3, 1 };
                        binaryTree.buildFromPostorderInorder(post, in, 5);
                        rebuildBinaryVisualTree(); binaryLevelSuccess = true;
                        searchResult = "Correct! Tree reconstructed from Postorder + Inorder.";
                    }
                    else
                    {
                        binaryLevelSuccess = false;
                        registerPenalty(1, 25);
                        searchResult = "Not quite. Check the traversal order and try again.";
                    }
                }
            }
            else if (selectedLevel == 3)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 175.f }, { 190.f, 35.f })) binaryInputField = 1;
                else if (isMouseOver(mousePosition, { width - 230.f, 265.f }, { 190.f, 35.f })) binaryInputField = 2;
                else if (isMouseOver(mousePosition, { width - 230.f, 215.f }, { 190.f, 35.f }))
                {
                    binaryInputField = 0;
                    binaryHeightShown = (binaryHeightInput == "3");
                    if (!binaryHeightShown) registerPenalty(1, 25);
                    searchResult = binaryHeightShown ? "Height correct!" : "Incorrect height. Count levels from root to deepest leaf.";
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 305.f }, { 190.f, 35.f }))
                {
                    binaryInputField = 0;
                    binaryDiameterShown = (binaryDiameterInput == "4");
                    if (!binaryDiameterShown) registerPenalty(1, 25);
                    searchResult = binaryDiameterShown ? "Diameter correct!" : "Incorrect diameter. Count nodes on the longest path.";
                }
                binaryLevelSuccess = binaryHeightShown && binaryDiameterShown;
                if (binaryLevelSuccess) searchResult = "Both measurements are correct. Vault unlocked!";
            }
            else if (selectedLevel == 4)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 175.f }, { 190.f, 35.f })) binaryInputField = 1;
                else if (isMouseOver(mousePosition, { width - 230.f, 265.f }, { 190.f, 35.f })) binaryInputField = 2;
                else if (isMouseOver(mousePosition, { width - 230.f, 215.f }, { 190.f, 35.f }))
                {
                    binaryInputField = 0;
                    binaryLcaShown = (binaryLcaInput == "2");
                    if (!binaryLcaShown) registerPenalty(1, 25);
                    searchResult = binaryLcaShown ? "Correct LCA!" : "Incorrect. Find the lowest node that is an ancestor of both 4 and 5.";
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 305.f }, { 190.f, 35.f }))
                {
                    binaryInputField = 0;
                    binaryPathShown = (binaryPathInput == "124");
                    if (!binaryPathShown) registerPenalty(1, 25);
                    searchResult = binaryPathShown ? "Correct path!" : "Incorrect path. Start at the root and end at node 4.";
                }
                binaryLevelSuccess = binaryLcaShown && binaryPathShown;
                if (binaryLevelSuccess) searchResult = "LCA and path verified. Vault unlocked!";
            }
            else if (selectedLevel == 5)
            {
                if (!binaryMirrorDone)
                {
                    if (isMouseOver(mousePosition, { width - 230.f, 175.f }, { 190.f, 35.f })) binaryInputField = 1;
                    else if (isMouseOver(mousePosition, { width - 230.f, 215.f }, { 190.f, 35.f }))
                    {
                        binaryInputField = 0;
                        if (binaryMirrorInput == "13254")
                        {
                            binaryTree.mirror(); rebuildBinaryVisualTree();
                            binaryMirrorDone = true; binaryMirrored = true;
                            searchResult = "Correct mirrored traversal! Now decide whether the tree is symmetric.";
                        }
                        else
                        {
                            registerPenalty(1, 25);
                            searchResult = "Incorrect mirrored preorder. Swap left and right at every node.";
                        }
                    }
                }
                else
                {
                    if (isMouseOver(mousePosition, { width - 230.f, 285.f }, { 90.f, 38.f }))
                    {
                        binarySymmetryChecked = true; binaryLevelSuccess = false;
                        registerPenalty(1, 25);
                        searchResult = "Incorrect. Inspect both sides as mirror images.";
                    }
                    else if (isMouseOver(mousePosition, { width - 130.f, 285.f }, { 90.f, 38.f }))
                    {
                        binarySymmetryChecked = true; binaryLevelSuccess = true;
                        searchResult = "Correct! The mirrored tree is not symmetric.";
                    }
                }
            }
        }

        else if (selectedAct == 3)
        {
            // ACT 3 - AVL: level completion is enabled only after the challenge is solved.
            if (isMouseOver(mousePosition, { 800.f, 620.f }, { 170.f, 50.f }))
            {
                if (avlLevelSuccess)
                {
                    avlLevelSuccess = false;
                    completeCurrentLevel();
                }
            }
            else if (isMouseOver(mousePosition, { 30.f, 620.f }, { 150.f, 50.f }))
            {
                searchInputActive = false;
                searchResult.clear();
                currentScreen = LEVEL_INTRO;
            }
            else if (isMouseOver(mousePosition, { width - 230.f, 185.f }, { 190.f, 35.f }))
            {
                searchInputActive = true;
            }
            else if (selectedLevel == 1)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 235.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    if (searchInput.empty()) searchResult = "Enter the expected balance factor for node 50.";
                    else
                    {
                        int expectedBF = stoi(searchInput);
                        int actualBF = avlTree.balanceFactor(50);
                        avlBalanceFactorChecked = (actualBF != 999 && expectedBF == actualBF);
                        if (!avlBalanceFactorChecked) registerPenalty(1, 25);
                        searchResult = avlBalanceFactorChecked ? "Correct! Node 50 has balance factor 0." : "Incorrect. Recheck the left and right subtree heights of node 50.";
                        searchInput.clear();
                    }
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 280.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    avlBalanceVerified = avlTree.isBalanced();
                    searchResult = avlBalanceVerified ? "All nodes are AVL balanced." : "Tree is NOT AVL balanced.";
                }
                avlLevelSuccess = avlBalanceFactorChecked && avlBalanceVerified;
                if (avlLevelSuccess) searchResult = "Both checks complete. Level cleared!";
            }
            else if (selectedLevel == 2)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 235.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    if (searchInput.empty()) searchResult = "Enter pivot value 30 first.";
                    else if (stoi(searchInput) != 30) {
                        searchResult = "Incorrect pivot. The unbalanced root is 30.";
                        registerPenalty(1, 50);
                    }
                    else
                    {
                        avlTree.reset();
                        avlTree.insertDemo(30); avlTree.insertDemo(40); avlTree.insertDemo(50);
                        if (avlTree.rotateLeftAt(30) && avlTree.isBalanced())
                        {
                            rebuildAVLVisualTree();
                            avlSingleRotationDone = true;
                            searchResult = "Correct! You repaired the RR imbalance with a left rotation.";
                        }
                        else
                    {
                        registerPenalty(1, 25);
                        searchResult = "Rotation failed. Try the correct pivot and direction.";
                    }
                    }
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 280.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    searchResult = "That direction is not correct for this RR imbalance. Use a left rotation.";
                    registerPenalty(1, 50);
                }
                avlLevelSuccess = avlSingleRotationDone;
            }
            else if (selectedLevel == 3)
            {
                searchInputActive = false;
                if (isMouseOver(mousePosition, { width - 230.f, 235.f }, { 190.f, 38.f }))
                {
                    avlTree.reset();
                    avlTree.insertDemo(30); avlTree.insertDemo(10); avlTree.insertDemo(20);
                    bool first = avlTree.rotateLeftAt(10);
                    bool second = first && avlTree.rotateRightAt(30);
                    rebuildAVLVisualTree();
                    avlLRDone = second && avlTree.isBalanced();
                    searchResult = avlLRDone ? "LR double rotation repaired successfully." : "LR rotation failed.";
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 280.f }, { 190.f, 38.f }))
                {
                    avlTree.reset();
                    avlTree.insertDemo(30); avlTree.insertDemo(50); avlTree.insertDemo(40);
                    bool first = avlTree.rotateRightAt(50);
                    bool second = first && avlTree.rotateLeftAt(30);
                    rebuildAVLVisualTree();
                    avlRLDone = second && avlTree.isBalanced();
                    searchResult = avlRLDone ? "RL double rotation repaired successfully." : "RL rotation failed.";
                }
                avlLevelSuccess = avlLRDone && avlRLDone;
                if (avlLevelSuccess) searchResult = "Both double-rotation challenges complete!";
            }
            else if (selectedLevel == 4)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 235.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    if (searchInput.empty()) searchResult = "Enter a value to insert.";
                    else
                    {
                        int value = stoi(searchInput);
                        int sizeBefore = avlTree.getRoot() ? avlTree.getRoot()->size : 0;
                        avlTree.insert(value);
                        int sizeAfter = avlTree.getRoot() ? avlTree.getRoot()->size : 0;
                        rebuildAVLVisualTree();
                        avlInsertDone = (sizeAfter == sizeBefore + 1) && avlTree.isBalanced();
                        avlInsertedValue = value;
                        searchResult = "Inserted. " + avlTree.getLastRotation();
                        if (avlTree.getLastRotation().empty()) searchResult = "Inserted; no rotation was needed.";
                        searchInput.clear();
                    }
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 280.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    if (searchInput.empty()) searchResult = "Enter a value to delete.";
                    else
                    {
                        int value = stoi(searchInput);
                        if (!avlInsertDone || value != avlInsertedValue)
                        {
                            searchResult = "Delete the same value you inserted in this level.";
                            searchInput.clear();
                        }
                        else
                        {
                            int sizeBefore = avlTree.getRoot() ? avlTree.getRoot()->size : 0;
                            avlTree.remove(value);
                            int sizeAfter = avlTree.getRoot() ? avlTree.getRoot()->size : 0;
                            rebuildAVLVisualTree();
                            avlDeleteDone = (sizeAfter == sizeBefore - 1) && avlTree.isBalanced();
                            searchResult = "Deleted. " + avlTree.getLastRotation();
                            if (avlTree.getLastRotation().empty()) searchResult = "Delete completed; no rotation was needed.";
                            searchInput.clear();
                        }
                    }
                }
                avlLevelSuccess = avlInsertDone && avlDeleteDone;
                if (avlLevelSuccess) searchResult = "Insertion and deletion completed. Level cleared!";
            }
            else if (selectedLevel == 5)
            {
                if (isMouseOver(mousePosition, { width - 230.f, 235.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    avlKthDone = (searchInput == "40");
                    if (!avlKthDone) registerPenalty(1, 25);
                    searchResult = avlKthDone ? "Correct! The 3rd smallest value is 40." : "Incorrect. Enter the 3rd smallest value.";
                    searchInput.clear();
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 280.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    avlRankDone = (searchInput == "5");
                    if (!avlRankDone) registerPenalty(1, 25);
                    searchResult = avlRankDone ? "Correct! Five values are less than or equal to 60." : "Incorrect. Enter the rank of 60.";
                    searchInput.clear();
                }
                else if (isMouseOver(mousePosition, { width - 230.f, 325.f }, { 190.f, 38.f }))
                {
                    searchInputActive = false;
                    avlRangeDone = (searchInput == "5");
                    if (!avlRangeDone) registerPenalty(1, 25);
                    searchResult = avlRangeDone ? "Correct! There are 5 values in [20, 60]." : "Incorrect. Enter the count in the range [20, 60].";
                    searchInput.clear();
                }
                avlLevelSuccess = avlKthDone && avlRankDone && avlRangeDone;
                if (avlLevelSuccess) searchResult = "All order-statistics challenges solved!";
            }
        }
    }
    else if (currentScreen == RESULT_SCREEN)
    {
        handleResultClick(mousePosition);
    }

    else if (currentScreen == SANDBOX)
    {
        handleSandboxClick(mousePosition);
    }

    else if (currentScreen == LEADERBOARD)
    {
        handleLeaderboardClick(mousePosition);
    }
}

void Game::completeCurrentLevel()
{
    int actIndex = selectedAct - 1;
    int levelIndex = selectedLevel - 1;

    // Calculate stars according to the project rubric.
    if (alarmSteps <= optimalSteps && penaltyCount == 0)
    {
        currentLevelStars = 3;
    }
    else if (alarmSteps <= 1.25 * optimalSteps &&
        penaltyCount <= 1)
    {
        currentLevelStars = 2;
    }
    else if (alarmSteps < alarmCapacity)
    {
        currentLevelStars = 1;
    }
    else
    {
        currentLevelStars = 0;
    }

    // A hint can reduce the maximum possible stars.
    if (currentLevelStars > starCap)
    {
        currentLevelStars = starCap;
    }

    // Project scoring formula.
    currentLevelScore =
        1000 -
        (10 * alarmSteps) -
        penaltyPoints +
        bonusPoints;

    if (currentLevelScore < 0)
    {
        currentLevelScore = 0;
    }

    // Store the best star result for this level.
    if (currentLevelStars > levelStars[actIndex][levelIndex])
    {
        levelStars[actIndex][levelIndex] = currentLevelStars;
    }

    // Store the best score for this level.
    if (currentLevelScore > levelScores[actIndex][levelIndex])
    {
        levelScores[actIndex][levelIndex] = currentLevelScore;
    }

    // Award campaign points only on first completion.
    if (!levelCompleted[actIndex][levelIndex])
    {
        playerScore += currentLevelScore;
    }

    levelCompleted[actIndex][levelIndex] = true;

    // Unlock next level.
    if (selectedLevel < 5)
    {
        levelUnlocked[actIndex][levelIndex + 1] = true;
    }
    else if (selectedAct < 4)
    {
        actUnlocked[actIndex + 1] = true;
        levelUnlocked[actIndex + 1][0] = true;
    }

    // Check all 20 campaign levels.
    finalVaultUnlocked = true;

    for (int act = 0; act < 4; act++)
    {
        for (int level = 0; level < 5; level++)
        {
            if (!levelCompleted[act][level])
            {
                finalVaultUnlocked = false;
            }
        }
    }

    // Unlocks, stars and campaign score remain in memory for this run.
    currentScreen = RESULT_SCREEN;
}


// Check whether mouse is inside a button
bool Game::isMouseOver(Vector2i mousePosition, Vector2f position, Vector2f size)
{
    return mousePosition.x >= position.x &&
        mousePosition.x <= position.x + size.x &&
        mousePosition.y >= position.y &&
        mousePosition.y <= position.y + size.y;
}


// Draw main menu
void Game::drawMainMenu()
{
    drawCenteredText("VAULT HEIST", 100.f, 55);
    drawCenteredText("THE LIVING VAULT", 165.f, 25);

    float centerX = static_cast<float>(window.getSize().x) / 2.f;

    drawButton("CAMPAIGN", { centerX - 150.f, 225.f }, { 300.f, 48.f });
    drawButton("ENDLESS MODE", { centerX - 150.f, 285.f }, { 300.f, 48.f });
    drawButton("SANDBOX", { centerX - 150.f, 345.f }, { 300.f, 48.f });
    drawButton("LEADERBOARD", { centerX - 150.f, 405.f }, { 300.f, 48.f });
    drawButton("SETTINGS", { centerX - 150.f, 465.f }, { 300.f, 48.f });
}


// Draw campaign map
void Game::drawCampaignMap()
{
    drawCenteredText("CAMPAIGN MAP", 90.f, 45);
    drawCenteredText("Complete each act to unlock the next one", 150.f, 22);

    float centerX = static_cast<float>(window.getSize().x) / 2.f;

    drawButton("ACT 1 - BINARY TREE",
        { centerX - 150.f, 210.f }, { 300.f, 60.f }, actUnlocked[0]);

    drawButton("ACT 2 - BST",
        { centerX - 150.f, 290.f }, { 300.f, 60.f }, actUnlocked[1]);

    drawButton("ACT 3 - AVL TREE",
        { centerX - 150.f, 370.f }, { 300.f, 60.f }, actUnlocked[2]);

    drawButton("ACT 4 - HEAP FORTRESS",
        { centerX - 150.f, 450.f }, { 300.f, 60.f }, actUnlocked[3]);

    drawButton("BACK", { 30.f, 600.f }, { 150.f, 50.f });
}

// Draw level selection
void Game::drawLevelSelect()
{
    if (selectedAct == 1)
    {
        drawCenteredText("ACT 1 - BINARY TREE", 100.f, 40);
    }
    else if (selectedAct == 2)
    {
        drawCenteredText("ACT 2 - SORTED WING", 100.f, 40);
    }
    else if (selectedAct == 3)
    {
        drawCenteredText("ACT 3 - AVL TREE", 100.f, 40);
    }
    else if (selectedAct == 4)
    {
        drawCenteredText("ACT 4 - HEAP FORTRESS", 100.f, 40);
    }

    drawCenteredText("Choose a level", 180.f, 22);

    float centerX = static_cast<float>(window.getSize().x) / 2.f;

    int actIndex = selectedAct - 1;

    drawButton("LEVEL 1",
        { centerX - 180.f, 230.f }, { 110.f, 65.f },
        levelUnlocked[actIndex][0]);

    drawButton("LEVEL 2",
        { centerX - 55.f, 230.f }, { 110.f, 65.f },
        levelUnlocked[actIndex][1]);

    drawButton("LEVEL 3",
        { centerX + 70.f, 230.f }, { 110.f, 65.f },
        levelUnlocked[actIndex][2]);

    drawButton("LEVEL 4",
        { centerX - 180.f, 320.f }, { 110.f, 65.f },
        levelUnlocked[actIndex][3]);

    drawButton("LEVEL 5",
        { centerX - 55.f, 320.f }, { 110.f, 65.f },
        levelUnlocked[actIndex][4]);

    drawButton("BACK", { 30.f, 600.f }, { 150.f, 50.f });
}


// Draw level introduction
void Game::drawLevelIntro()
{
    float centerX = static_cast<float>(window.getSize().x) / 2.f;
    if (currentLevelDefinitionLoaded)
    {
        drawCenteredText(currentLevelDefinition.title, 100.f, 30);
        drawCenteredText(currentLevelDefinition.description, 165.f, 16);
    }
    else if (selectedAct == 1)
    {
        drawCenteredText("ACT 1 - BINARY TREE", 100.f, 38);
        drawCenteredText("LEVEL " + to_string(selectedLevel), 200.f, 28);
        drawCenteredText("Explore binary tree traversals and operations.", 270.f, 20);
        drawCenteredText("Understand how nodes are connected.", 310.f, 18);
    }
    else if (selectedAct == 3)
    {
        drawCenteredText("ACT 3 - AVL TREE", 100.f, 38);
        drawCenteredText("LEVEL " + to_string(selectedLevel), 200.f, 28);
        drawCenteredText("Maintain a height-balanced search tree.", 270.f, 20);
        drawCenteredText("Explore rotations, insertion and deletion.", 310.f, 18);
    }
    else if (selectedAct == 4)
    {
        drawCenteredText("ACT 4 - HEAP FORTRESS", 100.f, 38);

        if (selectedLevel == 1)
        {
            drawCenteredText("LEVEL 1 - ACTIVATE THE VAULT", 200.f, 28);
            drawCenteredText("Build a Max Heap from the given array.", 270.f, 20);
            drawCenteredText("Every parent must be greater than or equal to its children.", 310.f, 18);
        }
        else if (selectedLevel == 2)
        {
            drawCenteredText("LEVEL 2 - REPAIR THE SECURITY LOCKS", 200.f, 28);
            drawCenteredText("Restore the Max Heap property.", 270.f, 20);
            drawCenteredText("Use heapify to repair the disturbed heap.", 310.f, 18);
        }
        else if (selectedLevel == 3)
        {
            drawCenteredText("LEVEL 3 - EXTRACT GREATEST TREASURE", 200.f, 28);
            drawCenteredText("Repeatedly extract the maximum element.", 270.f, 20);
            drawCenteredText("Restore the heap after every extraction.", 310.f, 18);
        }
        else if (selectedLevel == 4)
        {
            drawCenteredText("LEVEL 4 - RACE AGAINST GUARDS", 200.f, 28);
            drawCenteredText("Perform heap operations within the allowed limits.", 270.f, 20);
            drawCenteredText("Complete the challenge efficiently.", 310.f, 18);
        }
        else if (selectedLevel == 5)
        {
            drawCenteredText("LEVEL 5 - FINAL VAULT", 200.f, 28);
            drawCenteredText("Complete Heap Sort.", 270.f, 20);
            drawCenteredText("Arrange the final array in ascending order.", 310.f, 18);
        }
    }
    else if (selectedAct == 2)
    {
        drawCenteredText("ACT 2 - BINARY SEARCH TREE", 100.f, 34);
        drawCenteredText("LEVEL " + to_string(selectedLevel), 190.f, 28);

        if (selectedLevel == 1)
        {
            drawCenteredText("SEARCH HEIST", 245.f, 24);
            drawCenteredText("Find the target by comparing it with each node.", 290.f, 19);
            drawCenteredText("Choose LEFT for a smaller value and RIGHT for a larger value.", 325.f, 17);
        }
        else if (selectedLevel == 2)
        {
            drawCenteredText("STASH LOOT", 245.f, 24);
            drawCenteredText("Insert each new value in its correct BST position.", 290.f, 19);
            drawCenteredText("Smaller values go left; larger values go right.", 325.f, 17);
        }
        else if (selectedLevel == 3)
        {
            drawCenteredText("STEAL AND COLLAPSE", 245.f, 24);
            drawCenteredText("Delete nodes and identify the correct deletion case.", 290.f, 19);
            drawCenteredText("Practice leaf, one-child, and two-child deletion.", 325.f, 17);
        }
        else if (selectedLevel == 4)
        {
            drawCenteredText("RANGE RAID", 245.f, 24);
            drawCenteredText("Find all values inside the requested range.", 290.f, 19);
            drawCenteredText("Use BST ordering to avoid exploring irrelevant subtrees.", 325.f, 17);
        }
        else
        {
            drawCenteredText("THE LAZY ARCHITECT", 245.f, 24);
            drawCenteredText("Build and inspect a BST, then search its values.", 290.f, 19);
            drawCenteredText("Notice how insertion order affects tree height.", 325.f, 17);
        }
    }

    drawButton("START LEVEL", { centerX - 150.f, 450.f }, { 300.f, 60.f });
    drawButton("BACK", { 30.f, 600.f }, { 150.f, 50.f });
}


void Game::drawGameplay()
{
    // ACT 1 - BINARY TREE
    if (selectedAct == 1)
    {
        drawBinaryGameplay();
    }

    // ACT 2 - BST
    else if (selectedAct == 2)
    {
        float width = static_cast<float>(window.getSize().x);

        // Top HUD
        drawPanel({ 20.f, 15.f }, { width - 40.f, 65.f });
        drawText("LEVEL " + to_string(selectedLevel), { 40.f, 35.f }, 22);
        drawText("BST ACT", { width - 180.f, 35.f }, 22);

        // Mission panel
        drawPanel({ 20.f, 100.f }, { 230.f, 470.f });
        drawText("MISSION", { 40.f, 120.f }, 25);

        if (selectedLevel == 1)
        {
            drawText("SEARCH HEIST", { 40.f, 170.f }, 18);
            drawText("Find the target", { 40.f, 210.f }, 16);
            drawText("using BST rules.", { 40.f, 235.f }, 16);
            drawText("Choose LEFT or", { 40.f, 280.f }, 16);
            drawText("RIGHT at each", { 40.f, 305.f }, 16);
            drawText("comparison.", { 40.f, 330.f }, 16);
        }
        else if (selectedLevel == 2)
        {
            drawText("STASH LOOT", { 40.f, 170.f }, 18);
            drawText("Insert a new value", { 40.f, 210.f }, 16);
            drawText("in its correct BST", { 40.f, 235.f }, 16);
            drawText("position.", { 40.f, 260.f }, 16);
        }
        else if (selectedLevel == 3)
        {
            drawText("STEAL AND", { 40.f, 170.f }, 18);
            drawText("COLLAPSE", { 40.f, 195.f }, 18);
            drawText("Learn the three", { 40.f, 245.f }, 16);
            drawText("BST deletion cases.", { 40.f, 270.f }, 16);
        }
        else if (selectedLevel == 4)
        {
            drawText("RANGE RAID", { 40.f, 170.f }, 18);
            drawText("Find all values", { 40.f, 210.f }, 16);
            drawText("inside the given", { 40.f, 235.f }, 16);
            drawText("range.", { 40.f, 260.f }, 16);
            drawText("Skip unnecessary", { 40.f, 305.f }, 16);
            drawText("subtrees.", { 40.f, 330.f }, 16);
        }
        else if (selectedLevel == 5)
        {
            drawText("LAZY ARCHITECT", { 40.f, 170.f }, 18);
            drawText("Insert values in", { 40.f, 210.f }, 16);
            drawText("sorted order and", { 40.f, 235.f }, 16);
            drawText("observe how the", { 40.f, 260.f }, 16);
            drawText("BST becomes", { 40.f, 285.f }, 16);
            drawText("unbalanced.", { 40.f, 310.f }, 16);
        }

        // Tree visualization panel
        drawPanel({ 270.f, 100.f }, { width - 540.f, 470.f });
        drawText("TREE VISUALIZATION", { 290.f, 115.f }, 20);

        renderer.drawTree(window, visualRoot);

        // Operations panel
        drawPanel({ width - 250.f, 100.f }, { 230.f, 470.f });

        // Draw the interface for the selected BST level
        if (selectedLevel == 1)
        {
            drawBSTLevel1();
        }
        else if (selectedLevel == 2)
        {
            drawBSTLevel2();
        }
        else if (selectedLevel == 3)
        {
            drawBSTLevel3();
        }
        else if (selectedLevel == 4)
        {
            drawBSTLevel4();
        }
        else if (selectedLevel == 5)
        {
            drawBSTLevel5();
        }

        // Bottom toolbar
        drawButton("BACK", { 30.f, 620.f }, { 150.f, 50.f });
        drawButton("UNDO", { 220.f, 620.f }, { 150.f, 50.f });
        if (settings.hintsEnabled)
            drawButton("RESET", { 600.f, 620.f }, { 150.f, 50.f });
        drawButton("COMPLETE LEVEL", { 800.f, 620.f }, { 170.f, 50.f },
            bstLevelSuccess);
        if (settings.hintsEnabled)
        {
            drawText("HINT", { 40.f, 390.f }, 16);
            drawText(getCurrentLevelHint(), { 40.f, 415.f }, 13);
        }
    }

    // ACT 3 - AVL TREE
    else if (selectedAct == 3)
    {
        drawAVLGameplay();
    }

    // ACT 4 - MAX HEAP
    else if (selectedAct == 4)
    {
        drawHeapGameplay();
    }
}



// ============================================================
// SANDBOX MODE - independent practice using the project's DS
// ============================================================

void Game::resetSandbox()
{
    int pre[] = { 50, 30, 20, 40, 70, 60, 80 };
    int in[] = { 20, 30, 40, 50, 60, 70, 80 };
    sandboxBinaryTree.buildFromPreorderInorder(pre, in, 7);

    sandboxBST.clear();
    sandboxBST.insert(50);
    sandboxBST.insert(30);
    sandboxBST.insert(70);
    sandboxBST.insert(20);
    sandboxBST.insert(40);
    sandboxBST.insert(60);
    sandboxBST.insert(80);

    sandboxAVLTree.reset();
    sandboxAVLTree.insert(50);
    sandboxAVLTree.insert(30);
    sandboxAVLTree.insert(70);
    sandboxAVLTree.insert(20);
    sandboxAVLTree.insert(40);
    sandboxAVLTree.insert(60);
    sandboxAVLTree.insert(80);

    int heapValues[] = { 20, 50, 35, 10, 40, 25 };
    sandboxHeap.loadArray(heapValues, 6);

    sandboxInput.clear();
    sandboxInputActive = false;
    sandboxOutput = "Sandbox reset. Select an operation to experiment.";
}

void Game::runSandboxOperation(int operation)
{
    int value = 0;
    bool needsValue =
        (sandboxStructure == 2 && (operation == 1 || operation == 2 || operation == 3)) ||
        (sandboxStructure == 3 && (operation == 1 || operation == 2)) ||
        (sandboxStructure == 4 && operation == 1);

    if (needsValue)
    {
        if (sandboxInput.empty())
        {
            sandboxOutput = "Enter a numeric value first.";
            return;
        }
        try { value = stoi(sandboxInput); }
        catch (...) { sandboxOutput = "Invalid number."; return; }
    }

    if (sandboxStructure == 1)
    {
        Node* root = sandboxBinaryTree.getRoot();
        if (operation == 1) sandboxOutput = "PREORDER: " + getBinaryTraversal(root, 0);
        else if (operation == 2) sandboxOutput = "INORDER: " + getBinaryTraversal(root, 1);
        else if (operation == 3) sandboxOutput = "POSTORDER: " + getBinaryTraversal(root, 2);
        else if (operation == 4) sandboxOutput = "LEVEL ORDER: " + getBinaryTraversal(root, 3);
        else if (operation == 5) sandboxOutput = "Tree height: " + to_string(sandboxBinaryTree.height()) + " levels.";
        else if (operation == 6) sandboxOutput = "Tree diameter: " + to_string(sandboxBinaryTree.diameter()) + " nodes.";
        else if (operation == 7)
        {
            sandboxBinaryTree.mirror();
            sandboxOutput = "Binary tree mirrored. New preorder: " + getBinaryTraversal(sandboxBinaryTree.getRoot(), 0);
        }
    }
    else if (sandboxStructure == 2)
    {
        if (operation == 1)
        {
            int path[100], length = 0;
            if (sandboxBST.search(value, path, &length))
                sandboxOutput = "Value already exists in the BST.";
            else
            {
                sandboxBST.insert(value);
                sandboxOutput = "Inserted " + to_string(value) + " into the BST.";
            }
        }
        else if (operation == 2)
        {
            int path[100], length = 0;
            if (sandboxBST.search(value, path, &length))
            {
                sandboxOutput = "Found. Search path: ";
                for (int i = 0; i < length; ++i)
                {
                    if (i) sandboxOutput += " -> ";
                    sandboxOutput += to_string(path[i]);
                }
            }
            else sandboxOutput = "Value not found in the BST.";
        }
        else if (operation == 3)
        {
            sandboxOutput = sandboxBST.deleteValue(value) ?
                "Deleted " + to_string(value) + " from the BST." :
                "Value not found; nothing deleted.";
        }
        else if (operation == 4)
        {
            sandboxBST.clear();
            sandboxOutput = "BST cleared.";
        }

        string values;
        appendInorder(sandboxBST.getRoot(), values);
        sandboxOutput += "\nBST INORDER: " + (values.empty() ? string("empty") : values);
    }
    else if (sandboxStructure == 3)
    {
        if (operation == 1)
        {
            sandboxAVLTree.insert(value);
            sandboxOutput = "Inserted " + to_string(value) + ". " + sandboxAVLTree.getLastRotation();
            if (sandboxAVLTree.getLastRotation().empty()) sandboxOutput = "Inserted " + to_string(value) + "; no rotation required.";
        }
        else if (operation == 2)
        {
            sandboxAVLTree.remove(value);
            sandboxOutput = "Delete operation applied for " + to_string(value) + ". " + sandboxAVLTree.getLastRotation();
        }
        else if (operation == 3)
            sandboxOutput = sandboxAVLTree.isBalanced() ? "AVL property is satisfied." : "AVL property is violated.";
        else if (operation == 4)
        {
            sandboxAVLTree.reset();
            sandboxOutput = "AVL tree reset.";
        }

        string values;
        appendAVLInorder(sandboxAVLTree.getRoot(), values);
        sandboxOutput += "\nAVL INORDER: " + (values.empty() ? string("empty") : values);
    }
    else if (sandboxStructure == 4)
    {
        if (operation == 1)
        {
            if (sandboxInput.empty()) { sandboxOutput = "Enter a numeric value first."; return; }
            sandboxHeap.insert(value);
            sandboxOutput = "Inserted " + to_string(value) + " into the Max Heap.";
        }
        else if (operation == 2)
        {
            int maximum = 0;
            sandboxOutput = sandboxHeap.extractMax(&maximum) ?
                "Extracted maximum: " + to_string(maximum) :
                "Heap is empty.";
        }
        else if (operation == 3)
        {
            sandboxHeap.buildMaxHeap();
            sandboxOutput = "Build-Max-Heap completed.";
        }
        else if (operation == 4)
        {
            sandboxHeap.heapSort();
            sandboxOutput = "Heap Sort completed.";
        }
        else if (operation == 5)
            sandboxOutput = sandboxHeap.isMaxHeap() ? "Max Heap property is valid." : "Max Heap property is NOT valid.";

        sandboxOutput += "\nHEAP ARRAY: ";
        if (sandboxHeap.getSize() == 0) sandboxOutput += "empty";
        for (int i = 0; i < sandboxHeap.getSize(); ++i)
        {
            int item = 0;
            sandboxHeap.getValueAt(i, &item);
            if (i) sandboxOutput += "  ";
            sandboxOutput += to_string(item);
        }
    }

    sandboxInput.clear();
    sandboxInputActive = false;
}

void Game::drawSandbox()
{
    float width = static_cast<float>(window.getSize().x);
    drawCenteredText("SANDBOX - DATA STRUCTURE LAB", 45.f, 30);
    drawText("Choose a structure", { 35.f, 105.f }, 19);

    drawButton("BINARY TREE", { 30.f, 145.f }, { 205.f, 42.f }, sandboxStructure != 1);
    drawButton("BST", { 30.f, 198.f }, { 205.f, 42.f }, sandboxStructure != 2);
    drawButton("AVL TREE", { 30.f, 251.f }, { 205.f, 42.f }, sandboxStructure != 3);
    drawButton("MAX HEAP", { 30.f, 304.f }, { 205.f, 42.f }, sandboxStructure != 4);

    drawPanel({ 255.f, 100.f }, { width - 275.f, 480.f });
    drawText("WORKSPACE", { 280.f, 120.f }, 22);

    string structureName = sandboxStructure == 1 ? "BINARY TREE" :
        sandboxStructure == 2 ? "BINARY SEARCH TREE" :
        sandboxStructure == 3 ? "AVL TREE" : "MAX HEAP";
    drawText("ACTIVE STRUCTURE: " + structureName, { 280.f, 165.f }, 17);

    drawText("INPUT VALUE", { 280.f, 220.f }, 15);
    RectangleShape inputBox({ 210.f, 38.f });
    inputBox.setPosition({ 280.f, 250.f });
    inputBox.setFillColor(Color(18, 22, 35));
    inputBox.setOutlineColor(sandboxInputActive ? Color(70, 180, 240) : Color(100, 120, 145));
    inputBox.setOutlineThickness(2.f);
    window.draw(inputBox);
    drawText(sandboxInput, { 292.f, 258.f }, 18);
    drawText("Click the input box, type digits, then choose an operation.", { 280.f, 305.f }, 13);

    drawText("OPERATIONS", { 560.f, 220.f }, 18);
    if (sandboxStructure == 1)
    {
        drawButton("PREORDER", { 560.f, 255.f }, { 170.f, 38.f });
        drawButton("INORDER", { 745.f, 255.f }, { 170.f, 38.f });
        drawButton("POSTORDER", { 560.f, 302.f }, { 170.f, 38.f });
        drawButton("LEVEL ORDER", { 745.f, 302.f }, { 170.f, 38.f });
        drawButton("HEIGHT", { 560.f, 349.f }, { 170.f, 38.f });
        drawButton("DIAMETER", { 745.f, 349.f }, { 170.f, 38.f });
        drawButton("MIRROR TREE", { 560.f, 396.f }, { 355.f, 38.f });
    }
    else if (sandboxStructure == 2)
    {
        drawButton("INSERT", { 560.f, 255.f }, { 170.f, 38.f });
        drawButton("SEARCH", { 745.f, 255.f }, { 170.f, 38.f });
        drawButton("DELETE", { 560.f, 302.f }, { 170.f, 38.f });
        drawButton("CLEAR BST", { 745.f, 302.f }, { 170.f, 38.f });
    }
    else if (sandboxStructure == 3)
    {
        drawButton("INSERT", { 560.f, 255.f }, { 170.f, 38.f });
        drawButton("DELETE", { 745.f, 255.f }, { 170.f, 38.f });
        drawButton("CHECK BALANCE", { 560.f, 302.f }, { 170.f, 38.f });
        drawButton("RESET AVL", { 745.f, 302.f }, { 170.f, 38.f });
    }
    else
    {
        drawButton("INSERT", { 560.f, 255.f }, { 170.f, 38.f });
        drawButton("EXTRACT MAX", { 745.f, 255.f }, { 170.f, 38.f });
        drawButton("BUILD HEAP", { 560.f, 302.f }, { 170.f, 38.f });
        drawButton("HEAP SORT", { 745.f, 302.f }, { 170.f, 38.f });
        drawButton("CHECK PROPERTY", { 560.f, 349.f }, { 355.f, 38.f });
    }

    drawText("RESULT", { 280.f, 455.f }, 18);
    drawText(sandboxOutput, { 280.f, 490.f }, 14);
    drawButton("RESET SANDBOX", { 560.f, 530.f }, { 170.f, 38.f });
    drawButton("BACK", { 30.f, 620.f }, { 150.f, 50.f });
}

void Game::handleSandboxClick(Vector2i mousePosition)
{
    if (isMouseOver(mousePosition, { 30.f, 620.f }, { 150.f, 50.f }))
    {
        sandboxInputActive = false;
        currentScreen = MAIN_MENU;
        return;
    }

    if (isMouseOver(mousePosition, { 30.f, 145.f }, { 205.f, 42.f })) sandboxStructure = 1;
    else if (isMouseOver(mousePosition, { 30.f, 198.f }, { 205.f, 42.f })) sandboxStructure = 2;
    else if (isMouseOver(mousePosition, { 30.f, 251.f }, { 205.f, 42.f })) sandboxStructure = 3;
    else if (isMouseOver(mousePosition, { 30.f, 304.f }, { 205.f, 42.f })) sandboxStructure = 4;
    else if (isMouseOver(mousePosition, { 280.f, 250.f }, { 210.f, 38.f }))
    {
        sandboxInputActive = true;
        return;
    }
    else if (isMouseOver(mousePosition, { 560.f, 530.f }, { 170.f, 38.f }))
    {
        resetSandbox();
        return;
    }
    else
    {
        int operation = 0;
        if (sandboxStructure == 1)
        {
            if (isMouseOver(mousePosition, { 560.f, 255.f }, { 170.f, 38.f })) operation = 1;
            else if (isMouseOver(mousePosition, { 745.f, 255.f }, { 170.f, 38.f })) operation = 2;
            else if (isMouseOver(mousePosition, { 560.f, 302.f }, { 170.f, 38.f })) operation = 3;
            else if (isMouseOver(mousePosition, { 745.f, 302.f }, { 170.f, 38.f })) operation = 4;
            else if (isMouseOver(mousePosition, { 560.f, 349.f }, { 170.f, 38.f })) operation = 5;
            else if (isMouseOver(mousePosition, { 745.f, 349.f }, { 170.f, 38.f })) operation = 6;
            else if (isMouseOver(mousePosition, { 560.f, 396.f }, { 355.f, 38.f })) operation = 7;
        }
        else if (sandboxStructure == 2)
        {
            if (isMouseOver(mousePosition, { 560.f, 255.f }, { 170.f, 38.f })) operation = 1;
            else if (isMouseOver(mousePosition, { 745.f, 255.f }, { 170.f, 38.f })) operation = 2;
            else if (isMouseOver(mousePosition, { 560.f, 302.f }, { 170.f, 38.f })) operation = 3;
            else if (isMouseOver(mousePosition, { 745.f, 302.f }, { 170.f, 38.f })) operation = 4;
        }
        else if (sandboxStructure == 3)
        {
            if (isMouseOver(mousePosition, { 560.f, 255.f }, { 170.f, 38.f })) operation = 1;
            else if (isMouseOver(mousePosition, { 745.f, 255.f }, { 170.f, 38.f })) operation = 2;
            else if (isMouseOver(mousePosition, { 560.f, 302.f }, { 170.f, 38.f })) operation = 3;
            else if (isMouseOver(mousePosition, { 745.f, 302.f }, { 170.f, 38.f })) operation = 4;
        }
        else
        {
            if (isMouseOver(mousePosition, { 560.f, 255.f }, { 170.f, 38.f })) operation = 1;
            else if (isMouseOver(mousePosition, { 745.f, 255.f }, { 170.f, 38.f })) operation = 2;
            else if (isMouseOver(mousePosition, { 560.f, 302.f }, { 170.f, 38.f })) operation = 3;
            else if (isMouseOver(mousePosition, { 745.f, 302.f }, { 170.f, 38.f })) operation = 4;
            else if (isMouseOver(mousePosition, { 560.f, 349.f }, { 355.f, 38.f })) operation = 5;
        }

        if (operation != 0)
        {
            if ((sandboxStructure == 2 || sandboxStructure == 3 || sandboxStructure == 4) &&
                (operation == 1 || (sandboxStructure == 2 && (operation == 2 || operation == 3)) ||
                    (sandboxStructure == 3 && operation == 2)))
            {
                if (sandboxInput.empty())
                {
                    sandboxOutput = "Enter a numeric value first.";
                    return;
                }
                try { (void)stoi(sandboxInput); }
                catch (...) { sandboxOutput = "Invalid number."; return; }
            }
            runSandboxOperation(operation);
        }
    }
}

// Load saved leaderboard entries from leaderboard.txt.
// Each line uses: score|player name
void Game::loadLeaderboard()
{
    leaderboardCount = 0;

    ifstream inputFile("leaderboard.txt");
    if (!inputFile.is_open())
    {
        // The file will be created when the first score is submitted.
        return;
    }

    string line;
    while (getline(inputFile, line))
    {
        size_t separator = line.find('|');
        if (separator == string::npos) continue;

        string scoreText = line.substr(0, separator);
        string name = line.substr(separator + 1);

        if (name.empty()) continue;

        int score = 0;
        try
        {
            score = stoi(scoreText);
        }
        catch (...)
        {
            continue;
        }

        if (score < 0) continue;

        // Insert each loaded entry into the fixed-size array in score order.
        if (leaderboardCount == LEADERBOARD_CAPACITY &&
            score <= leaderboardScores[LEADERBOARD_CAPACITY - 1])
        {
            continue;
        }

        int position = leaderboardCount;
        if (position >= LEADERBOARD_CAPACITY)
            position = LEADERBOARD_CAPACITY - 1;

        while (position > 0 && leaderboardScores[position - 1] < score)
        {
            if (position < LEADERBOARD_CAPACITY)
            {
                leaderboardScores[position] = leaderboardScores[position - 1];
                leaderboardNames[position] = leaderboardNames[position - 1];
            }
            --position;
        }

        if (position < LEADERBOARD_CAPACITY)
        {
            leaderboardScores[position] = score;
            leaderboardNames[position] = name;
            if (leaderboardCount < LEADERBOARD_CAPACITY)
                ++leaderboardCount;
        }
    }

    inputFile.close();
}

// Save the current top 10 entries to leaderboard.txt.
bool Game::saveLeaderboard()
{
    ofstream outputFile("leaderboard.txt", ios::out | ios::trunc);
    if (!outputFile.is_open())
        return false;

    for (int i = 0; i < leaderboardCount; ++i)
    {
        outputFile << leaderboardScores[i] << '|' << leaderboardNames[i] << '\n';
    }

    outputFile.close();
    return !outputFile.fail();
}

void Game::drawLeaderboard()
{
    drawCenteredText("LEADERBOARD", 55.f, 40);
    drawCenteredText("Campaign points - 100 points for each first-time level completion", 105.f, 16);

    drawPanel({ 100.f, 145.f }, { 800.f, 390.f });
    drawText("RANK", { 145.f, 165.f }, 17);
    drawText("PLAYER", { 260.f, 165.f }, 17);
    drawText("SCORE", { 690.f, 165.f }, 17);

    if (leaderboardCount == 0)
        drawText("No scores submitted yet.", { 145.f, 215.f }, 18);

    for (int i = 0; i < leaderboardCount; ++i)
    {
        drawText(to_string(i + 1), { 150.f, 205.f + i * 29.f }, 16);
        drawText(leaderboardNames[i], { 260.f, 205.f + i * 29.f }, 16);
        drawText(to_string(leaderboardScores[i]), { 690.f, 205.f + i * 29.f }, 16);
    }

    drawText("YOUR CAMPAIGN SCORE: " + to_string(playerScore), { 120.f, 555.f }, 18);
    drawText("PLAYER NAME:", { 440.f, 555.f }, 15);

    RectangleShape nameBox({ 210.f, 36.f });
    nameBox.setPosition({ 570.f, 548.f });
    nameBox.setFillColor(Color(18, 22, 35));
    nameBox.setOutlineColor(leaderboardNameActive ? Color(70, 180, 240) : Color(100, 120, 145));
    nameBox.setOutlineThickness(2.f);
    window.draw(nameBox);
    drawText(leaderboardName, { 580.f, 555.f }, 16);

    drawButton("SUBMIT SCORE", { 790.f, 548.f }, { 150.f, 38.f }, playerScore > 0);
    drawText(leaderboardMessage, { 120.f, 600.f }, 14);
    drawButton("BACK", { 30.f, 640.f }, { 150.f, 45.f });
}

void Game::handleLeaderboardClick(Vector2i mousePosition)
{
    if (isMouseOver(mousePosition, { 30.f, 640.f }, { 150.f, 45.f }))
    {
        leaderboardNameActive = false;
        currentScreen = MAIN_MENU;
    }
    else if (isMouseOver(mousePosition, { 570.f, 548.f }, { 210.f, 36.f }))
    {
        leaderboardNameActive = true;
    }
    else if (isMouseOver(mousePosition, { 790.f, 548.f }, { 150.f, 38.f }))
    {
        leaderboardNameActive = false;
        submitLeaderboardScore();
    }
}

void Game::submitLeaderboardScore()
{
    if (playerScore <= 0)
    {
        leaderboardMessage = "Complete at least one campaign level before submitting.";
        return;
    }
    if (leaderboardName.empty())
    {
        leaderboardMessage = "Enter your player name first.";
        return;
    }

    if (leaderboardCount == LEADERBOARD_CAPACITY &&
        playerScore <= leaderboardScores[LEADERBOARD_CAPACITY - 1])
    {
        leaderboardMessage = "Your score did not reach the top 10.";
        return;
    }

    int position = leaderboardCount;
    if (position >= LEADERBOARD_CAPACITY) position = LEADERBOARD_CAPACITY - 1;

    while (position > 0 && leaderboardScores[position - 1] < playerScore)
    {
        if (position < LEADERBOARD_CAPACITY)
        {
            leaderboardScores[position] = leaderboardScores[position - 1];
            leaderboardNames[position] = leaderboardNames[position - 1];
        }
        --position;
    }

    if (position < LEADERBOARD_CAPACITY)
    {
        leaderboardScores[position] = playerScore;
        leaderboardNames[position] = leaderboardName;
        if (leaderboardCount < LEADERBOARD_CAPACITY) ++leaderboardCount;

        if (saveLeaderboard())
            leaderboardMessage = "Score submitted and saved successfully!";
        else
            leaderboardMessage = "Score ranked, but leaderboard.txt could not be saved.";
    }
    else
    {
        leaderboardMessage = "Your score did not reach the top 10.";
    }
    leaderboardName.clear();
}

// Draw placeholder screens
void Game::drawPlaceholder(const string& title, const string& message)
{
    drawCenteredText(title, 150.f, 45);
    drawCenteredText(message, 260.f, 22);

    drawButton("BACK", { 30.f, 600.f }, { 150.f, 50.f });
}


// Draw a button
void Game::drawButton(const string& text, Vector2f position, Vector2f size, bool enabled)
{
    RectangleShape button(size);

    button.setPosition(position);
    button.setFillColor(enabled ? Color(45, 65, 95) : Color(65, 65, 65));
    button.setOutlineColor(Color(100, 160, 210));
    button.setOutlineThickness(2.f);

    window.draw(button);

    if (uiFontLoaded)
    {
        Text label(uiFont, text, 20);

        FloatRect bounds = label.getLocalBounds();

        label.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
            });

        label.setPosition({
            position.x + size.x / 2.f,
            position.y + size.y / 2.f
            });

        label.setFillColor(Color::White);

        window.draw(label);
    }
}


// Draw centered text
void Game::drawCenteredText(const string& text, float y, unsigned int fontSize)
{
    if (!uiFontLoaded)
    {
        return;
    }

    Text label(uiFont, text, fontSize);

    FloatRect bounds = label.getLocalBounds();

    label.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
        });

    label.setPosition({
        static_cast<float>(window.getSize().x) / 2.f,
        y
        });

    label.setFillColor(Color::White);

    window.draw(label);
}


// Draw text at a specific position
void Game::drawText(const string& text, Vector2f position, unsigned int fontSize)
{
    if (!uiFontLoaded)
    {
        return;
    }

    Text label(uiFont, text, fontSize);

    label.setPosition(position);
    label.setFillColor(Color::White);

    window.draw(label);
}


// Draw panel
void Game::drawPanel(Vector2f position, Vector2f size)
{
    RectangleShape panel(size);

    panel.setPosition(position);
    panel.setFillColor(Color(28, 35, 52));
    panel.setOutlineColor(Color(65, 85, 115));
    panel.setOutlineThickness(1.5f);

    window.draw(panel);
}


// Calculate visual tree positions
void Game::positionGameplayTree()
{
    float width = static_cast<float>(window.getSize().x);

    layoutEngine.calculatePositions(visualRoot, width * 0.5f, 200.f, 90.f);

    shiftTree(visualRoot, width * 0.25f);
}


// Shift visual tree horizontally
void Game::shiftTree(VisualNode* node, float offsetX)
{
    if (node == nullptr)
    {
        return;
    }

    node->position.x += offsetX;

    shiftTree(node->left, offsetX);
    shiftTree(node->right, offsetX);
}


// Convert a BST Node into a VisualNode
VisualNode* Game::convertToVisualTree(Node* node)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    VisualNode* visualNode = new VisualNode;

    visualNode->value = node->data;
    visualNode->left = convertToVisualTree(node->left);
    visualNode->right = convertToVisualTree(node->right);

    return visualNode;
}


// ACT 1 - Binary Tree
VisualNode* Game::convertBinaryToVisualTree(Node* node)
{
    if (node == nullptr)
        return nullptr;

    VisualNode* visualNode = new VisualNode;
    visualNode->value = node->data;

    visualNode->left = convertBinaryToVisualTree(node->left);
    visualNode->right = convertBinaryToVisualTree(node->right);

    return visualNode;
}


// ACT 3 - AVL Tree
VisualNode* Game::convertAVLToVisualTree(AVLNode* node)
{
    if (node == nullptr)
        return nullptr;

    VisualNode* visualNode = new VisualNode;
    visualNode->value = node->data;

    visualNode->left = convertAVLToVisualTree(node->left);
    visualNode->right = convertAVLToVisualTree(node->right);

    return visualNode;
}

// Delete visual tree to release its allocated memory
void Game::deleteVisualTree(VisualNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    deleteVisualTree(node->left);
    deleteVisualTree(node->right);

    delete node;
}


// Rebuild visual tree from the actual BST
void Game::rebuildVisualTree()
{
    deleteVisualTree(visualRoot);

    visualRoot = convertToVisualTree(bst.getRoot());

    positionGameplayTree();
}



void Game::rebuildBinaryVisualTree()
{
    deleteVisualTree(binaryVisualRoot);

    binaryVisualRoot = convertBinaryToVisualTree(binaryTree.getRoot());

    float width = (float)window.getSize().x;

    layoutEngine.calculatePositions(binaryVisualRoot, width * 0.5f, 200.f, 90.f);
    shiftTree(binaryVisualRoot, width * 0.25f);
}


void Game::rebuildAVLVisualTree()
{
    deleteVisualTree(avlVisualRoot);

    avlVisualRoot = convertAVLToVisualTree(avlTree.getRoot());

    float width = (float)window.getSize().x;

    layoutEngine.calculatePositions(avlVisualRoot, width * 0.5f, 200.f, 90.f);
    shiftTree(avlVisualRoot, width * 0.25f);
}
// Clear all highlighted nodes
void Game::clearHighlights(VisualNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    node->highlighted = false;

    clearHighlights(node->left);
    clearHighlights(node->right);
}


// Highlight a node with the given value
void Game::highlightNode(VisualNode* node, int value)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->value == value)
    {
        node->highlighted = true;
    }

    highlightNode(node->left, value);
    highlightNode(node->right, value);
}


// Perform BST search
void Game::performSearch()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int target = stoi(searchInput);

    int path[100];
    int pathLength = 0;

    clearHighlights(visualRoot);

    // Call your BST search function
    bool found = bst.search(target, path, &pathLength);

    // Highlight every visited node
    for (int i = 0; i < pathLength; i++)
    {
        highlightNode(visualRoot, path[i]);
    }

    // Build the search path text
    string pathText = "Path: ";

    for (int i = 0; i < pathLength; i++)
    {
        pathText += to_string(path[i]);

        if (i < pathLength - 1)
        {
            pathText += " -> ";
        }
    }

    if (found)
    {
        searchResult = "Found! " + pathText;
    }
    else
    {
        searchResult = "Not found. " + pathText;
    }
}

void Game::performInsert()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int value = stoi(searchInput);

    int path[100];
    int pathLength = 0;

    // Check whether the value already exists
    bool exists = bst.search(value, path, &pathLength);

    clearHighlights(visualRoot);

    if (exists)
    {
        // Highlight the existing value
        highlightNode(visualRoot, value);

        searchResult = "Duplicate! Value exists.";
        return;
    }

    // Insert the new value into the actual BST
    bst.insert(value);

    // Rebuild the visual tree to show the new node
    rebuildVisualTree();

    // Highlight the newly inserted node
    highlightNode(visualRoot, value);

    searchResult = "Successfully inserted!";
}

void Game::performDelete()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int value = stoi(searchInput);

    clearHighlights(visualRoot);

    bool deleted = bst.deleteValue(value);

    if (deleted)
    {
        rebuildVisualTree();
        searchResult = "Successfully deleted!";
    }
    else
    {
        searchResult = "Value not found!";
    }
}

void Game::performMinimum()
{
    int minimumValue;

    clearHighlights(visualRoot);

    if (bst.findMinimum(&minimumValue))
    {
        highlightNode(visualRoot, minimumValue);

        searchResult = "Minimum: " + to_string(minimumValue);
    }
    else
    {
        searchResult = "Tree is empty!";
    }
}

void Game::performMaximum()
{
    int maximumValue;

    clearHighlights(visualRoot);

    if (bst.findMaximum(&maximumValue))
    {
        highlightNode(visualRoot, maximumValue);

        searchResult = "Maximum: " + to_string(maximumValue);
    }
    else
    {
        searchResult = "Tree is empty!";
    }
}

void Game::performSuccessor()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int value = stoi(searchInput);
    int successorValue;

    clearHighlights(visualRoot);

    if (bst.findSuccessor(value, &successorValue))
    {
        highlightNode(visualRoot, successorValue);

        searchResult = "Successor: " + to_string(successorValue);
    }
    else
    {
        searchResult = "No successor found!";
    }
}

void Game::performPredecessor()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int value = stoi(searchInput);
    int predecessorValue;

    clearHighlights(visualRoot);

    if (bst.findPredecessor(value, &predecessorValue))
    {
        highlightNode(visualRoot, predecessorValue);

        searchResult = "Predecessor: " + to_string(predecessorValue);
    }
    else
    {
        searchResult = "No predecessor found!";
    }
}

// ACT 3 - AVL INSERT
void Game::performAVLInsert()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int value = stoi(searchInput);

    avlTree.insert(value);
    rebuildAVLVisualTree();

    clearHighlights(avlVisualRoot);
    highlightNode(avlVisualRoot, value);

    searchResult = "AVL value inserted successfully!";
    searchInput = "";
}

// ACT 3 - AVL DELETE
void Game::performAVLDelete()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    int value = stoi(searchInput);

    avlTree.remove(value);
    rebuildAVLVisualTree();

    clearHighlights(avlVisualRoot);

    searchResult = "AVL delete operation completed!";
    searchInput = "";
}

VisualNode* Game::convertHeapToVisualTree(int index)
{
    int value;

    if (!maxHeap.getValueAt(index, &value))
    {
        return nullptr;
    }

    VisualNode* node = new VisualNode;

    node->value = value;

    node->left = convertHeapToVisualTree(2 * index + 1);
    node->right = convertHeapToVisualTree(2 * index + 2);

    return node;
}


void Game::captureHeapAnimationSnapshot(int index)
{
    if (index < 0 || index > MAX_HEAP_ANIMATION_STEPS)
    {
        return;
    }

    int totalElements = maxHeap.getSize();

    if (totalElements > MAX_HEAP_ELEMENTS)
    {
        totalElements = MAX_HEAP_ELEMENTS;
    }

    heapAnimationSizes[index] = totalElements;

    for (int i = 0; i < totalElements; i++)
    {
        maxHeap.getValueAt(i, &heapAnimationStates[index][i]);
    }

    heapAnimationExtractedCounts[index] = heapExtractedCount;

    for (int i = 0; i < heapExtractedCount &&
        i < MAX_HEAP_ELEMENTS; i++)
    {
        heapAnimationExtracted[index][i] = heapExtractedValues[i];
    }

    heapAnimationStateCount = index + 1;
}


VisualNode* Game::convertHeapSnapshotToVisualTree(
    int values[], int count, int index)
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }

    VisualNode* node = new VisualNode;

    node->value = values[index];

    node->left = convertHeapSnapshotToVisualTree(
        values, count, 2 * index + 1);

    node->right = convertHeapSnapshotToVisualTree(
        values, count, 2 * index + 2);

    return node;
}


void Game::rebuildHeapVisualTree()
{
    deleteHeapVisualTree(heapVisualRoot);

    // Playback mode displays a saved snapshot.
    if (heapPlaybackMode &&
        animationController.getCurrentIndex() < heapAnimationStateCount)
    {
        int index = animationController.getCurrentIndex();

        heapVisualRoot = convertHeapSnapshotToVisualTree(
            heapAnimationStates[index],
            heapAnimationSizes[index],
            0);

        heapDisplayedAnimationIndex = index;
    }
    else
    {
        // Normal gameplay displays the actual heap.
        heapVisualRoot = convertHeapToVisualTree(0);

        heapDisplayedAnimationIndex = -1;
    }

    float width = static_cast<float>(window.getSize().x);

    layoutEngine.calculatePositions(
        heapVisualRoot, width * 0.5f, 200.f, 90.f);

    shiftTree(heapVisualRoot, width * 0.25f);
}


void Game::deleteHeapVisualTree(VisualNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    deleteHeapVisualTree(node->left);
    deleteHeapVisualTree(node->right);

    delete node;
}


void Game::drawHeapArray()
{
    drawText("Heap Array", Vector2f(420.f, 465.f), 24);

    int totalElements = maxHeap.getSize();

    int playbackIndex = animationController.getCurrentIndex();

    if (heapPlaybackMode &&
        playbackIndex >= 0 &&
        playbackIndex < heapAnimationStateCount)
    {
        totalElements = heapAnimationSizes[playbackIndex];
    }

    float cellWidth = 70.f;
    float cellHeight = 55.f;
    float gap = 10.f;

    float totalWidth = totalElements * cellWidth +
        (totalElements - 1) * gap;

    float startX = (window.getSize().x - totalWidth) / 2.f;

    for (int i = 0; i < totalElements; i++)
    {
        int value = 0;

        if (heapPlaybackMode)
        {
            value = heapAnimationStates[playbackIndex][i];
        }
        else
        {
            maxHeap.getValueAt(i, &value);
        }

        float x = startX + i * (cellWidth + gap);

        RectangleShape cell(Vector2f(cellWidth, cellHeight));

        cell.setPosition(Vector2f(x, 505.f));

        if (!heapPlaybackMode && selectedHeapIndex == i)
        {
            cell.setFillColor(Color(180, 120, 40));
        }
        else
        {
            cell.setFillColor(Color(45, 55, 75));
        }

        cell.setOutlineColor(Color::White);
        cell.setOutlineThickness(2.f);

        window.draw(cell);

        drawText(to_string(value), Vector2f(x + 20.f, 515.f), 22);

        drawText(to_string(i), Vector2f(x + 28.f, 565.f), 16);
    }
}


void Game::drawHeapGameplay()
{
    float width = static_cast<float>(window.getSize().x);

    drawPanel({ 20.f, 15.f }, { width - 40.f, 65.f });

    drawText("ACT 4 - HEAP FORTRESS", { 40.f, 35.f }, 22);
    drawText("LEVEL " + to_string(selectedLevel), { 800.f, 35.f }, 22);

    // Mission instructions
    drawPanel({ 20.f, 100.f }, { 230.f, 470.f });
    drawText("MISSION", { 40.f, 115.f }, 22);

    if (selectedLevel == 1)
    {
        drawText("Build a Max Heap", { 40.f, 160.f }, 16);
        drawText("by swapping values.", { 40.f, 185.f }, 16);
    }
    else if (selectedLevel == 2)
    {
        drawText("Repair the disturbed", { 40.f, 160.f }, 16);
        drawText("heap using swaps.", { 40.f, 185.f }, 16);
    }
    else if (selectedLevel == 3)
    {
        drawText("Extract each maximum", { 40.f, 160.f }, 16);
        drawText("manually and repair.", { 40.f, 185.f }, 16);
    }
    else if (selectedLevel == 4)
    {
        drawText("Extract all maxima", { 40.f, 160.f }, 16);
        drawText("before the alarm limit.", { 40.f, 185.f }, 16);
        drawText("Steps: " + to_string(heapSteps) +
            " / " + to_string(heapAlarmLimit), { 40.f, 215.f }, 16);
    }
    else if (selectedLevel == 5)
    {
        drawText("Build a heap, then", { 40.f, 160.f }, 16);
        drawText("perform Heap Sort.", { 40.f, 185.f }, 16);
    }

    if (settings.hintsEnabled)
    {
        drawText("HINT", { 40.f, 280.f }, 16);
        drawText(getCurrentLevelHint(), { 40.f, 305.f }, 13);
    }

    // Tree visualization
    if (heapVisualRoot != nullptr)
    {
        renderer.drawTree(window, heapVisualRoot);
    }

    // Active heap array
    drawHeapArray();


    // Extracted values / sorted values
    int displayedExtractedCount = heapExtractedCount;

    if (heapPlaybackMode)
    {
        displayedExtractedCount =
            heapAnimationExtractedCounts[
                animationController.getCurrentIndex()];
    }

    if (selectedLevel == 3 || selectedLevel == 4)
    {
        string extractedText = "EXTRACTED MAXIMA: ";

        for (int i = 0; i < displayedExtractedCount; i++)
        {
            int value = heapPlaybackMode
                ? heapAnimationExtracted[
                    animationController.getCurrentIndex()][i]
                        : heapExtractedValues[i];

                    extractedText += to_string(value) + " ";
        }

        drawText(extractedText, { 250.f, 575.f }, 16);
    }
    else if (selectedLevel == 5)
    {
        string sortedText = "SORTED: ";

        for (int i = displayedExtractedCount - 1; i >= 0; i--)
        {
            int value = heapPlaybackMode
                ? heapAnimationExtracted[
                    animationController.getCurrentIndex()][i]
                        : heapExtractedValues[i];

                    sortedText += to_string(value) + " ";
        }

        drawText(sortedText, { 250.f, 575.f }, 16);
    }


    drawHeapOperations();
    drawHeapEventLog();

    // Navigation and level completion
    drawButton("BACK", { 30.f, 620.f }, { 150.f, 50.f });

    drawButton("COMPLETE LEVEL",
        { 800.f, 620.f },
        { 170.f, 50.f },
        heapLevelSuccess);
}

void Game::highlightHeapNode(VisualNode* node, int targetIndex, int currentIndex)
{
    if (node == nullptr)
    {
        return;
    }

    if (currentIndex == targetIndex)
    {
        node->highlighted = true;
        return;
    }

    node->highlighted = false;

    highlightHeapNode(node->left, targetIndex, 2 * currentIndex + 1);
    highlightHeapNode(node->right, targetIndex, 2 * currentIndex + 2);
}

void Game::drawHeapOperations()
{
    drawText("PLAYER ACTIONS", { 760.f, 180.f }, 22);

    if (selectedLevel == 1 || selectedLevel == 2)
    {
        drawText("Select two array", { 760.f, 225.f }, 14);
        drawText("positions to swap.", { 760.f, 245.f }, 14);
    }
    else if (selectedLevel == 3 || selectedLevel == 4)
    {
        if (heapAwaitingRemove)
        {
            drawButton("REMOVE LAST",
                { 760.f, 230.f }, { 200.f, 40.f });
        }
        else if (heapNeedsHeapify)
        {
            drawText("Select a parent and", { 760.f, 225.f }, 14);
            drawText("its larger child.", { 760.f, 245.f }, 14);
        }
        else
        {
            drawText("Select ROOT and", { 760.f, 225.f }, 14);
            drawText("LAST array position.", { 760.f, 245.f }, 14);
        }
    }
    else if (selectedLevel == 5)
    {
        if (heapAwaitingRemove)
        {
            drawButton("MOVE MAX TO SORTED",
                { 760.f, 230.f }, { 200.f, 40.f });
        }
        else if (heapNeedsHeapify)
        {
            drawText("Repair the heap:", { 760.f, 225.f }, 14);
            drawText("swap parent with", { 760.f, 245.f }, 14);
            drawText("its larger child.", { 760.f, 265.f }, 14);
        }
        else if (heapSortBuilding)
        {
            drawText("Build a Max Heap", { 760.f, 225.f }, 14);
            drawText("by swapping values.", { 760.f, 245.f }, 14);
        }
        else
        {
            drawText("Select ROOT and", { 760.f, 225.f }, 14);
            drawText("LAST array position.", { 760.f, 245.f }, 14);
        }
    }

    drawButton("Undo", { 760.f, 310.f }, { 95.f, 40.f });
    drawButton("Replay", { 865.f, 310.f }, { 95.f, 40.f });

    drawText(heapResult, { 760.f, 380.f }, 15);

    drawButton("Reset Level",
        { 760.f, 535.f }, { 200.f, 40.f });
}

void Game::loadHeapLevel()
{
    heapLevelSuccess = false;
    heapPlaybackMode = false;
    heapDisplayedAnimationIndex = -1;
    heapAnimationStateCount = 0;
    heapEventCount = 0;

    animationController.setEvents(heapEvents, 0);

    heapLevelFailed = false;
    heapExtractedCount = 0;
    heapSteps = 0;
    selectedHeapIndex = -1;

    heapFirstSelected = -1;
    heapAwaitingRemove = false;
    heapNeedsHeapify = false;
    heapSortBuilding = (selectedLevel == 5);

    if (selectedLevel == 1)
    {
        // Unordered array: build a Max Heap
        int values[] = { 20, 45, 35, 10, 15, 30 };
        maxHeap.loadArray(values, 6);

        heapAlarmLimit = 8;
    }
    else if (selectedLevel == 2)
    {
        // Disturbed heap: repair it using Heapify
        int values[] = { 50, 30, 40, 60, 20, 10 };
        maxHeap.loadArray(values, 6);

        heapAlarmLimit = 8;
    }
    else if (selectedLevel == 3)
    {
        // Valid Max Heap: extract every maximum
        int values[] = { 90, 70, 80, 20, 50, 60 };
        maxHeap.loadArray(values, 6);

        heapAlarmLimit = 10;
    }
    else if (selectedLevel == 4)
    {
        int values[] = { 100, 60, 90, 20, 50, 70, 80, 10 };
        maxHeap.loadArray(values, 8);
        heapAlarmLimit = 25;
    }

    else if (selectedLevel == 5)
    {
        // Final independent sorting challenge
        int values[] = { 45, 20, 35, 10, 15, 30 };
        maxHeap.loadArray(values, 6);

        heapAlarmLimit = 8;
    }

    if (currentLevelDefinitionLoaded && currentLevelDefinition.initialCount > 0)
        maxHeap.loadArray(currentLevelDefinition.initialValues, currentLevelDefinition.initialCount);

    heapInput = "";
    heapResult = "";
    heapInputActive = false;

    heapEventCount = 0;
    heapAnimationStateCount = 0;

    animationController.setEvents(heapEvents, 0);

    // Save the initial heap as snapshot 0.
    captureHeapAnimationSnapshot(0);

    rebuildHeapVisualTree();

    canUndo = false;
}

void Game::saveHeapState()
{
    delete[] previousHeapState;

    previousHeapSize = maxHeap.getSize();

    previousHeapState = new int[previousHeapSize];

    for (int i = 0; i < previousHeapSize; i++)
    {
        maxHeap.getValueAt(i, &previousHeapState[i]);
    }

    previousHeapExtractedCount = heapExtractedCount;
    previousHeapSteps = heapSteps;
    previousHeapLevelSuccess = heapLevelSuccess;
    previousHeapLevelFailed = heapLevelFailed;

    previousHeapAwaitingRemove = heapAwaitingRemove;
    previousHeapNeedsHeapify = heapNeedsHeapify;
    previousHeapSortBuilding = heapSortBuilding;

    canUndo = true;
}

void Game::undoHeapOperation()
{
    if (!canUndo)
    {
        heapResult = "Nothing to undo!";
        return;
    }

    maxHeap.loadArray(previousHeapState, previousHeapSize);

    heapExtractedCount = previousHeapExtractedCount;
    heapSteps = previousHeapSteps;
    heapLevelSuccess = previousHeapLevelSuccess;
    heapLevelFailed = previousHeapLevelFailed;

    heapAwaitingRemove = previousHeapAwaitingRemove;
    heapNeedsHeapify = previousHeapNeedsHeapify;
    heapSortBuilding = previousHeapSortBuilding;

    heapFirstSelected = -1;

    rebuildHeapVisualTree();

    selectedHeapIndex = -1;

    heapResult = "Operation undone!";

    canUndo = false;
}


void Game::replayHeapLevel()
{
    if (heapEventCount == 0)
    {
        heapResult = "No operations recorded yet!";
        return;
    }

    heapPlaybackMode = true;

    animationController.reset();

    rebuildHeapVisualTree();

    heapResult = "Playback restarted from the beginning.";
}


void Game::addHeapEvent(string event)
{
    if (heapEventCount >= MAX_HEAP_ANIMATION_STEPS)
    {
        return;
    }

    heapEvents[heapEventCount] = event;

    heapEventCount++;

    // Save the heap AFTER this operation.
    captureHeapAnimationSnapshot(heapEventCount);

    // Update the controller with the recorded operations.
    animationController.setEvents(heapEvents, heapEventCount);

    // Return the display to the actual current gameplay state.
    heapPlaybackMode = false;
    heapDisplayedAnimationIndex = -1;
}


void Game::drawHeapEventLog()
{
    drawPanel({ 190.f, 610.f }, { 570.f, 75.f });

    string status = "PAUSED";

    if (animationController.isPlaying())
    {
        status = "PLAYING";
    }
    else if (animationController.isFinished())
    {
        status = "FINISHED";
    }

    drawText(
        "EVENT LOG | " + status +
        " | SPEED: " +
        to_string(animationController.getSpeed()) + "x",
        { 205.f, 615.f },
        14);

    int startIndex = heapEventCount - 5;

    if (startIndex < 0)
    {
        startIndex = 0;
    }

    float x = 205.f;

    for (int i = startIndex; i < heapEventCount; i++)
    {
        drawText(heapEvents[i], { x, 640.f }, 11);
        x += 105.f;
    }

    drawText(
        "CURRENT: " + animationController.getCurrentEvent(),
        { 205.f, 660.f },
        11);

    drawText(
        "SPACE: PLAY/PAUSE | RIGHT: STEP | +/-: SPEED | R: REPLAY",
        { 450.f, 660.f },
        10);
}


// ACT 1 - BINARY TREE GAMEPLAY
void Game::drawBinaryGameplay()
{
    float width = static_cast<float>(window.getSize().x);
    drawPanel({ 20.f, 15.f }, { width - 40.f, 65.f });
    drawText("LEVEL " + to_string(selectedLevel), { 40.f, 35.f }, 22);
    drawText("ACT 1 - BINARY TREE", { width - 300.f, 35.f }, 22);

    drawPanel({ 20.f, 100.f }, { 230.f, 470.f });
    drawText("MISSION", { 40.f, 120.f }, 24);
    if (selectedLevel == 1) { drawText("Choose the correct", { 40.f,180.f }, 16); drawText("PREORDER traversal.", { 40.f,210.f }, 16); drawText("Root - Left - Right", { 40.f,260.f }, 15); }
    else if (selectedLevel == 2) { drawText("Reconstruct the", { 40.f,180.f }, 17); drawText("tree from traversals.", { 40.f,210.f }, 16); drawText("Inorder: 4 2 5 1 3", { 40.f,260.f }, 14); }
    else if (selectedLevel == 3) { drawText("Enter the tree's", { 40.f,180.f }, 16); drawText("height and diameter.", { 40.f,210.f }, 16); drawText("Height = levels", { 40.f,260.f }, 14); drawText("Diameter = nodes", { 40.f,285.f }, 14); }
    else if (selectedLevel == 4) { drawText("Find the LCA of", { 40.f,180.f }, 16); drawText("nodes 4 and 5, then", { 40.f,210.f }, 16); drawText("enter the path to 4.", { 40.f,240.f }, 16); }
    else { drawText("Enter the mirrored", { 40.f,180.f }, 16); drawText("preorder traversal.", { 40.f,210.f }, 16); drawText("Then judge symmetry.", { 40.f,240.f }, 16); }

    drawPanel({ 270.f, 100.f }, { width - 540.f, 470.f });
    drawText("TREE VISUALIZATION", { 290.f, 115.f }, 20);
    renderer.drawTree(window, binaryVisualRoot);

    drawPanel({ width - 250.f, 100.f }, { 230.f, 470.f });
    if (selectedLevel == 1)
    {
        drawText("SELECT PREORDER", { width - 230.f,135.f }, 16);
        drawButton("1 - 2 - 4 - 5 - 3", { width - 230.f,190.f }, { 190.f,38.f });
        drawButton("4 - 2 - 5 - 1 - 3", { width - 230.f,240.f }, { 190.f,38.f });
        drawButton("4 - 5 - 2 - 3 - 1", { width - 230.f,290.f }, { 190.f,38.f });
        drawButton("1 - 2 - 3 - 4 - 5", { width - 230.f,340.f }, { 190.f,38.f });
    }
    else if (selectedLevel == 2)
    {
        drawText("GIVEN INORDER: 4 2 5 1 3", { width - 230.f,130.f }, 12);
        drawButton(binaryUsePostorder ? "MODE: POSTORDER" : "MODE: PREORDER", { width - 230.f,155.f }, { 190.f,35.f });
        drawText("ENTER SEQUENCE", { width - 230.f,200.f }, 14);
        RectangleShape box({ 190.f,35.f }); box.setPosition({ width - 230.f,220.f }); box.setFillColor(Color(18, 22, 35)); box.setOutlineColor(binaryInputField == 1 ? Color(70, 180, 240) : Color(100, 120, 145)); box.setOutlineThickness(2.f); window.draw(box);
        drawText(binaryAnswerInput, { width - 220.f,227.f }, 17);
        drawButton("CHECK & BUILD", { width - 230.f,270.f }, { 190.f,38.f });
    }
    else if (selectedLevel == 3)
    {
        drawText("HEIGHT (LEVELS)", { width - 230.f,140.f }, 14);
        RectangleShape h({ 190.f,35.f }); h.setPosition({ width - 230.f,175.f }); h.setFillColor(Color(18, 22, 35)); h.setOutlineColor(binaryInputField == 1 ? Color(70, 180, 240) : Color(100, 120, 145)); h.setOutlineThickness(2.f); window.draw(h); drawText(binaryHeightInput, { width - 220.f,182.f }, 16);
        drawButton("CHECK HEIGHT", { width - 230.f,215.f }, { 190.f,35.f }, !binaryHeightShown);
        drawText("DIAMETER (NODES)", { width - 230.f,240.f }, 14);
        RectangleShape d({ 190.f,35.f }); d.setPosition({ width - 230.f,265.f }); d.setFillColor(Color(18, 22, 35)); d.setOutlineColor(binaryInputField == 2 ? Color(70, 180, 240) : Color(100, 120, 145)); d.setOutlineThickness(2.f); window.draw(d); drawText(binaryDiameterInput, { width - 220.f,272.f }, 16);
        drawButton("CHECK DIAMETER", { width - 230.f,305.f }, { 190.f,35.f }, !binaryDiameterShown);
    }
    else if (selectedLevel == 4)
    {
        drawText("LCA OF NODES 4 & 5", { width - 230.f,140.f }, 13);
        RectangleShape a({ 190.f,35.f }); a.setPosition({ width - 230.f,175.f }); a.setFillColor(Color(18, 22, 35)); a.setOutlineColor(binaryInputField == 1 ? Color(70, 180, 240) : Color(100, 120, 145)); a.setOutlineThickness(2.f); window.draw(a); drawText(binaryLcaInput, { width - 220.f,182.f }, 16);
        drawButton("CHECK LCA", { width - 230.f,215.f }, { 190.f,35.f }, !binaryLcaShown);
        drawText("PATH TO NODE 4", { width - 230.f,240.f }, 14);
        RectangleShape b({ 190.f,35.f }); b.setPosition({ width - 230.f,265.f }); b.setFillColor(Color(18, 22, 35)); b.setOutlineColor(binaryInputField == 2 ? Color(70, 180, 240) : Color(100, 120, 145)); b.setOutlineThickness(2.f); window.draw(b); drawText(binaryPathInput, { width - 220.f,272.f }, 16);
        drawButton("CHECK PATH", { width - 230.f,305.f }, { 190.f,35.f }, !binaryPathShown);
    }
    else
    {
        if (!binaryMirrorDone)
        {
            drawText("MIRRORED PREORDER", { width - 230.f,145.f }, 13);
            RectangleShape m({ 190.f,35.f }); m.setPosition({ width - 230.f,175.f }); m.setFillColor(Color(18, 22, 35)); m.setOutlineColor(binaryInputField == 1 ? Color(70, 180, 240) : Color(100, 120, 145)); m.setOutlineThickness(2.f); window.draw(m); drawText(binaryMirrorInput, { width - 220.f,182.f }, 16);
            drawButton("VERIFY & MIRROR", { width - 230.f,215.f }, { 190.f,35.f });
        }
        else
        {
            drawText("IS THE TREE SYMMETRIC?", { width - 230.f,235.f }, 13);
            drawButton("YES", { width - 230.f,285.f }, { 90.f,38.f });
            drawButton("NO", { width - 130.f,285.f }, { 90.f,38.f });
        }
    }
    if (settings.hintsEnabled)
    {
        drawText("HINT", { 40.f, 365.f }, 16);
        drawText(getCurrentLevelHint(), { 40.f, 390.f }, 13);
    }
    drawText(searchResult, { width - 230.f,365.f }, 12);
    drawButton("COMPLETE LEVEL", { 800.f,620.f }, { 170.f,50.f }, binaryLevelSuccess);
    drawButton("BACK", { 30.f,620.f }, { 150.f,50.f });
}


// ACT 3 - AVL TREE GAMEPLAY
void Game::drawAVLGameplay()
{
    float width = static_cast<float>(window.getSize().x);
    drawPanel({ 20.f, 15.f }, { width - 40.f, 65.f });
    drawText("LEVEL " + to_string(selectedLevel), { 40.f, 35.f }, 22);
    drawText("ACT 3 - AVL TREE", { width - 250.f, 35.f }, 22);

    drawPanel({ 20.f, 100.f }, { 230.f, 470.f });
    drawText("MISSION", { 40.f, 120.f }, 24);
    if (selectedLevel == 1)
    {
        drawText("Inspect node balance", { 40.f, 180.f }, 15);
        drawText("factors and verify", { 40.f, 210.f }, 15);
        drawText("AVL balance.", { 40.f, 240.f }, 15);
    }
    else if (selectedLevel == 2)
    {
        drawText("Perform a single", { 40.f, 180.f }, 16);
        drawText("left or right", { 40.f, 210.f }, 16);
        drawText("rotation manually.", { 40.f, 240.f }, 16);
    }
    else if (selectedLevel == 3)
    {
        drawText("Perform LR and RL", { 40.f, 180.f }, 16);
        drawText("double rotations.", { 40.f, 210.f }, 16);
        drawText("Reset to retry.", { 40.f, 250.f }, 15);
    }
    else if (selectedLevel == 4)
    {
        drawText("Insert or delete", { 40.f, 180.f }, 16);
        drawText("values and observe", { 40.f, 210.f }, 16);
        drawText("automatic rotations.", { 40.f, 240.f }, 16);
    }
    else
    {
        drawText("Use subtree sizes", { 40.f, 180.f }, 16);
        drawText("to find kth, rank", { 40.f, 210.f }, 16);
        drawText("and range count.", { 40.f, 240.f }, 16);
    }

    drawPanel({ 270.f, 100.f }, { width - 540.f, 470.f });
    drawText("TREE VISUALIZATION", { 290.f, 115.f }, 20);
    renderer.drawTree(window, avlVisualRoot);

    drawPanel({ width - 250.f, 100.f }, { 230.f, 470.f });
    drawText("AVL CHALLENGE", { width - 230.f, 120.f }, 18);
    string inputLabel = "Value / answer:";
    if (selectedLevel == 1) inputLabel = "Expected BF (node 50):";
    else if (selectedLevel == 2) inputLabel = "Pivot (30):";
    else if (selectedLevel == 5) inputLabel = "Your answer:";
    drawText(inputLabel, { width - 230.f, 155.f }, 15);

    RectangleShape inputBox({ 190.f, 35.f });
    inputBox.setPosition({ width - 230.f, 175.f });
    inputBox.setFillColor(Color(18, 22, 35));
    inputBox.setOutlineColor(searchInputActive ? Color(70, 180, 240) : Color(100, 120, 145));
    inputBox.setOutlineThickness(2.f);
    window.draw(inputBox);
    drawText(searchInput.empty() ? "Enter value..." : searchInput,
        { width - 220.f, 182.f }, 16);

    if (selectedLevel == 1)
    {
        drawButton("CHECK BALANCE FACTOR", { width - 230.f, 235.f }, { 190.f, 38.f });
        drawButton("VERIFY AVL TREE", { width - 230.f, 280.f }, { 190.f, 38.f });
    }
    else if (selectedLevel == 2)
    {
        drawButton("ROTATE LEFT AT x", { width - 230.f, 235.f }, { 190.f, 38.f });
        drawButton("ROTATE RIGHT AT x", { width - 230.f, 280.f }, { 190.f, 38.f });
    }
    else if (selectedLevel == 3)
    {
        drawButton("LR DOUBLE ROTATION", { width - 230.f, 235.f }, { 190.f, 38.f });
        drawButton("RL DOUBLE ROTATION", { width - 230.f, 280.f }, { 190.f, 38.f });
    }
    else if (selectedLevel == 4)
    {
        drawButton("INSERT VALUE", { width - 230.f, 235.f }, { 190.f, 38.f });
        drawButton("DELETE VALUE", { width - 230.f, 280.f }, { 190.f, 38.f });
    }
    else
    {
        drawButton("KTH SMALLEST", { width - 230.f, 235.f }, { 190.f, 38.f });
        drawButton("RANK OF x", { width - 230.f, 280.f }, { 190.f, 38.f });
        drawButton("COUNT RANGE 20-60", { width - 230.f, 325.f }, { 190.f, 38.f });
    }

    drawText("Height: " + to_string(avlTree.getHeight()) +
        (avlTree.isBalanced() ? " | AVL balanced" : " | Not balanced"),
        { width - 230.f, 390.f }, 12);
    drawText(searchResult, { width - 230.f, 425.f }, 12);
    if (settings.hintsEnabled)
    {
        drawText("HINT", { 40.f, 335.f }, 16);
        drawText(getCurrentLevelHint(), { 40.f, 360.f }, 13);
    }
    drawButton("BACK", { 30.f, 620.f }, { 150.f, 50.f });
    drawButton("COMPLETE LEVEL", { 800.f, 620.f }, { 170.f, 50.f }, avlLevelSuccess);
}


void Game::drawResultScreen()
{
    float centerX = static_cast<float>(window.getSize().x) / 2.f;

    // Display the appropriate result heading
    if (levelFailedByAlarm)
    {
        drawCenteredText("ALARM TRIGGERED!", 65.f, 38);
        drawCenteredText("The vault security system caught you.", 115.f, 20);
        drawCenteredText("You earned 0 stars. Retry the level.", 150.f, 18);
    }
    else if (finalVaultUnlocked)
    {
        drawCenteredText("FINAL VAULT UNLOCKED!", 65.f, 38);
        drawCenteredText("You completed all 20 campaign levels!", 115.f, 22);
        drawCenteredText("THE LIVING VAULT HAS BEEN CONQUERED!", 150.f, 18);
    }
    else
    {
        drawCenteredText("LEVEL COMPLETED!", 65.f, 38);

        drawCenteredText(
            "ACT " + to_string(selectedAct) +
            " - LEVEL " + to_string(selectedLevel),
            120.f, 22
        );
    }

    // Display earned stars
    string starsText = "STARS: ";

    for (int i = 0; i < currentLevelStars; i++)
    {
        starsText += "* ";
    }

    if (currentLevelStars == 0)
    {
        starsText += "NONE";
    }

    drawCenteredText(starsText, 205.f, 28);

    // Display steps and optimal steps
    drawCenteredText(
        "STEPS: " + to_string(alarmSteps) +
        " | OPTIMAL: " + to_string(optimalSteps),
        260.f, 20
    );

    // Display alarm information
    drawCenteredText(
        "ALARM: " + to_string(alarmSteps) +
        " / " + to_string(alarmCapacity),
        295.f, 18
    );

    // Display penalties and deductions
    drawCenteredText(
        "PENALTIES: " + to_string(penaltyCount) +
        " | POINT DEDUCTIONS: " + to_string(penaltyPoints),
        330.f, 18
    );

    // Display level score
    drawCenteredText(
        "LEVEL SCORE: " + to_string(currentLevelScore),
        365.f, 21
    );

    // Display total campaign score
    drawCenteredText(
        "TOTAL CAMPAIGN SCORE: " + to_string(playerScore),
        400.f, 20
    );

    // Retry button
    drawButton(
        "RETRY LEVEL",
        { centerX - 150.f, 450.f },
        { 300.f, 45.f }
    );

    // Next level button (only if the level was not failed)
    if ((selectedLevel < 5 || selectedAct < 4) && !levelFailedByAlarm)
    {
        drawButton(
            "NEXT LEVEL",
            { centerX - 150.f, 505.f },
            { 300.f, 45.f }
        );
    }

    // Campaign map button
    drawButton(
        "CAMPAIGN MAP",
        { centerX - 150.f, 560.f },
        { 300.f, 45.f }
    );
}



void Game::handleResultClick(Vector2i mousePosition)
{
    float centerX = static_cast<float>(window.getSize().x) / 2.f;

    // Retry current level
    if (isMouseOver(mousePosition,
        { centerX - 150.f, 450.f }, { 300.f, 45.f }))
    {
        currentScreen = LEVEL_INTRO;
    }

    // Move to the next level
    else if (isMouseOver(mousePosition,
        { centerX - 150.f, 505.f }, { 300.f, 45.f }) &&
        (selectedLevel < 5 || selectedAct < 4) &&
        !levelFailedByAlarm)
    {
        if (selectedLevel < 5)
        {
            selectedLevel++;
        }
        else if (selectedAct < 4)
        {
            selectedAct++;
            selectedLevel = 1;
        }

        currentLevelDefinitionLoaded =
            levelRepository.load(selectedAct, selectedLevel, currentLevelDefinition);
        if (currentLevelDefinitionLoaded)
        {
            campaignRandomSeed = currentLevelDefinition.seed;
            randomGenerator.setSeed(campaignRandomSeed);
        }

        currentScreen = LEVEL_INTRO;
    }

    // Return to campaign map
    else if (isMouseOver(mousePosition,
        { centerX - 150.f, 560.f }, { 300.f, 45.f }))
    {
        currentScreen = CAMPAIGN_MAP;
    }
}


void Game::startBSTSearch()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a target value first.";
        return;
    }

    bstSearchTarget = stoi(searchInput);

    bstCurrentNode = bst.getRoot();

    bstComparisons = 0;
    bstSearchPathLength = 0;

    bstLevelSuccess = false;
    bstSearchStarted = true;

    clearHighlights(visualRoot);

    if (bstCurrentNode == nullptr)
    {
        searchResult = "BST is empty!";
        bstSearchStarted = false;
        return;
    }

    // Examine the root node
    bstComparisons++;

    bstSearchPath[bstSearchPathLength] = bstCurrentNode->data;
    bstSearchPathLength++;

    highlightNode(visualRoot, bstCurrentNode->data);

    if (bstCurrentNode->data == bstSearchTarget)
    {
        searchResult = "Target found!";
        bstLevelSuccess = true;
        bstSearchStarted = false;
    }
    else
    {
        searchResult = "At " + to_string(bstCurrentNode->data) +
            ". Choose LEFT or RIGHT.";
    }
}


void Game::moveBSTLeft()
{
    if (!bstSearchStarted || bstCurrentNode == nullptr)
    {
        return;
    }

    // Left is correct only if target is smaller
    if (bstSearchTarget >= bstCurrentNode->data)
    {
        searchResult = "Wrong direction! Choose RIGHT.";
        registerPenalty(1, 25);
        return;
    }

    // Move to left child
    bstCurrentNode = bstCurrentNode->left;

    if (bstCurrentNode == nullptr)
    {
        searchResult = "Target not found! Left child is empty.";
        bstSearchStarted = false;
        return;
    }

    bstComparisons++;

    bstSearchPath[bstSearchPathLength] = bstCurrentNode->data;
    bstSearchPathLength++;

    highlightNode(visualRoot, bstCurrentNode->data);

    if (bstCurrentNode->data == bstSearchTarget)
    {
        searchResult = "Target found!";
        bstLevelSuccess = true;
        bstSearchStarted = false;
    }
    else
    {
        searchResult = "At " + to_string(bstCurrentNode->data) +
            ". Choose LEFT or RIGHT.";
    }
}


void Game::moveBSTRight()
{
    if (!bstSearchStarted || bstCurrentNode == nullptr)
    {
        return;
    }

    // Right is correct only if target is larger
    if (bstSearchTarget <= bstCurrentNode->data)
    {
        searchResult = "Wrong direction! Choose LEFT.";
        registerPenalty(1, 25);
        return;
    }

    // Move to right child
    bstCurrentNode = bstCurrentNode->right;

    if (bstCurrentNode == nullptr)
    {
        searchResult = "Target not found! Right child is empty.";
        bstSearchStarted = false;
        return;
    }

    bstComparisons++;

    bstSearchPath[bstSearchPathLength] = bstCurrentNode->data;
    bstSearchPathLength++;

    highlightNode(visualRoot, bstCurrentNode->data);

    if (bstCurrentNode->data == bstSearchTarget)
    {
        searchResult = "Target found!";
        bstLevelSuccess = true;
        bstSearchStarted = false;
    }
    else
    {
        searchResult = "At " + to_string(bstCurrentNode->data) +
            ". Choose LEFT or RIGHT.";
    }
}

void Game::performRangeQuery()
{
    if (rangeLowInput.empty() || rangeHighInput.empty())
    {
        searchResult = "Enter both range limits.";
        return;
    }

    int low = stoi(rangeLowInput);
    int high = stoi(rangeHighInput);

    if (low > high)
    {
        searchResult = "Invalid range!";
        return;
    }

    int output[100];
    int count = 0;

    bst.rangeQuery(low, high, output, count);

    searchResult = "Range: ";

    for (int i = 0; i < count; i++)
    {
        searchResult += to_string(output[i]);

        if (i < count - 1)
            searchResult += ", ";
    }

    if (count == 0)
        searchResult = "No values in this range.";
}

void Game::startRangeRaid()
{
    if (rangeLowInput.empty() || rangeHighInput.empty())
    {
        searchResult = "Enter both range limits.";
        return;
    }

    rangeLow = stoi(rangeLowInput);
    rangeHigh = stoi(rangeHighInput);

    if (rangeLow > rangeHigh)
    {
        searchResult = "Lower limit must be smaller.";
        return;
    }

    // Reset traversal information.
    rangeStackTop = -1;
    rangeResultCount = 0;

    rangeNodesVisited = 0;
    rangeSubtreesPruned = 0;
    rangeCorrectDecisions = 0;
    rangeWrongDecisions = 0;

    rangeCurrentNode = nullptr;
    rangeDecisionType = 0;

    rangeQueryFinished = false;
    rangeQueryStarted = true;

    // Start traversal from the root.
    if (bst.getRoot() != nullptr)
    {
        rangeStack[++rangeStackTop] = bst.getRoot();
    }

    searchResult = "Range raid started!";

    prepareNextRangeNode();
}

void Game::prepareNextRangeNode()
{
    rangeCurrentNode = nullptr;

    if (rangeStackTop < 0)
    {
        finishRangeRaid();
        return;
    }

    rangeCurrentNode = rangeStack[rangeStackTop--];

    rangeNodesVisited++;

    if (rangeCurrentNode->data < rangeLow)
    {
        rangeDecisionType = 1;
    }
    else if (rangeCurrentNode->data > rangeHigh)
    {
        rangeDecisionType = 2;
    }
    else
    {
        rangeDecisionType = 3;
    }
}

void Game::handleRangeDecision(int decision)
{
    if (!rangeQueryStarted || rangeQueryFinished ||
        rangeCurrentNode == nullptr)
    {
        return;
    }

    if (decision != rangeDecisionType)
    {
        rangeWrongDecisions++;
        registerPenalty(1, 25);
        searchResult = "Incorrect decision! Try again.";
        return;
    }

    rangeCorrectDecisions++;

    if (rangeDecisionType == 1)
    {
        // Current node is smaller than the lower limit.
        // Its entire left subtree can be skipped.

        rangeSubtreesPruned++;

        if (rangeCurrentNode->right != nullptr)
        {
            rangeStack[++rangeStackTop] = rangeCurrentNode->right;
        }

        searchResult = "Correct! Skip the left subtree.";
    }
    else if (rangeDecisionType == 2)
    {
        // Current node is greater than the upper limit.
        // Its entire right subtree can be skipped.

        rangeSubtreesPruned++;

        if (rangeCurrentNode->left != nullptr)
        {
            rangeStack[++rangeStackTop] = rangeCurrentNode->left;
        }

        searchResult = "Correct! Skip the right subtree.";
    }
    else
    {
        // Current node is inside the requested range.

        rangeResults[rangeResultCount++] = rangeCurrentNode->data;

        // Push right first so that left is processed first.
        if (rangeCurrentNode->right != nullptr)
        {
            rangeStack[++rangeStackTop] = rangeCurrentNode->right;
        }

        if (rangeCurrentNode->left != nullptr)
        {
            rangeStack[++rangeStackTop] = rangeCurrentNode->left;
        }

        searchResult = "Correct! Explore both subtrees.";
    }

    prepareNextRangeNode();
}

void Game::finishRangeRaid()
{
    rangeCurrentNode = nullptr;
    rangeQueryFinished = true;

    // Sort results in ascending order.
    for (int i = 1; i < rangeResultCount; i++)
    {
        int key = rangeResults[i];
        int j = i - 1;

        while (j >= 0 && rangeResults[j] > key)
        {
            rangeResults[j + 1] = rangeResults[j];
            j--;
        }

        rangeResults[j + 1] = key;
    }

    searchResult = "Range raid completed!";

    bstLevelSuccess = true;
}

void Game::resetRangeRaid()
{
    rangeLowInput = "";
    rangeHighInput = "";

    rangeLowInputActive = false;
    rangeHighInputActive = false;

    rangeLow = 0;
    rangeHigh = 0;

    rangeQueryStarted = false;
    rangeQueryFinished = false;

    rangeCurrentNode = nullptr;

    rangeStackTop = -1;
    rangeResultCount = 0;

    rangeNodesVisited = 0;
    rangeSubtreesPruned = 0;
    rangeCorrectDecisions = 0;
    rangeWrongDecisions = 0;

    rangeDecisionType = 0;

    bstLevelSuccess = false;
    searchResult = "";
}


void Game::drawBSTLevel1()
{
    float width = static_cast<float>(window.getSize().x);

    drawText("SEARCH HEIST", { width - 230.f, 120.f }, 21);
    drawText("TARGET VALUE", { width - 230.f, 175.f }, 16);

    RectangleShape inputBox({ 190.f, 40.f });
    inputBox.setPosition({ width - 230.f, 205.f });
    inputBox.setFillColor(Color(18, 22, 35));
    inputBox.setOutlineColor(searchInputActive ?
        Color(70, 180, 240) : Color(100, 120, 145));
    inputBox.setOutlineThickness(2.f);
    window.draw(inputBox);

    drawText(searchInput.empty() ? "Enter value..." : searchInput,
        { width - 220.f, 215.f }, 18);

    drawButton("START SEARCH",
        { width - 230.f, 260.f }, { 190.f, 38.f });

    drawButton("GO LEFT",
        { width - 230.f, 310.f }, { 190.f, 38.f });

    drawButton("GO RIGHT",
        { width - 230.f, 355.f }, { 190.f, 38.f });

    drawText("COMPARISONS: " + to_string(bstComparisons),
        { width - 230.f, 410.f }, 15);

    string pathText = "PATH: ";

    for (int i = 0; i < bstSearchPathLength; i++)
    {
        pathText += to_string(bstSearchPath[i]);

        if (i < bstSearchPathLength - 1)
            pathText += " -> ";
    }

    drawText(pathText, { width - 230.f, 440.f }, 13);
    drawText(searchResult, { width - 230.f, 475.f }, 13);
}

void Game::drawBSTLevel2()
{
    float width = static_cast<float>(window.getSize().x);

    drawText("STASH LOOT", { width - 230.f, 120.f }, 20);

    // BEFORE INSERTION STARTS
    if (!bstInsertStarted)
    {
        drawText("VALUE TO INSERT:", { width - 230.f, 175.f }, 15);

        drawPanel({ width - 230.f, 205.f }, { 190.f, 40.f });
        drawText(searchInput.empty() ? "ENTER VALUE..." : searchInput,
            { width - 220.f, 213.f }, 16);

        drawButton("START INSERTION",
            { width - 230.f, 265.f }, { 190.f, 40.f });
    }
    else
    {
        drawText("INSERTING: " + to_string(bstInsertValue),
            { width - 230.f, 175.f }, 15);

        drawText("CURRENT NODE:",
            { width - 230.f, 215.f }, 15);

        if (bstInsertCurrentNode != nullptr)
        {
            drawText(to_string(bstInsertCurrentNode->data),
                { width - 230.f, 240.f }, 23);
        }

        drawText("Choose direction:",
            { width - 230.f, 290.f }, 15);

        if (!bstInsertReadyToInsert)
        {
            drawButton("GO LEFT",
                { width - 230.f, 325.f }, { 190.f, 40.f });

            drawButton("GO RIGHT",
                { width - 230.f, 375.f }, { 190.f, 40.f });
        }
        else
        {
            drawText("Empty position found!",
                { width - 230.f, 325.f }, 14);

            drawButton("INSERT HERE",
                { width - 230.f, 375.f }, { 190.f, 40.f });
        }

        drawText("Comparisons: " +
            to_string(bstInsertComparisons),
            { width - 230.f, 445.f }, 15);
    }

    drawText(searchResult,
        { width - 230.f, 500.f }, 13);

    drawText("BST RULE:",
        { width - 230.f, 545.f }, 14);

    drawText("Smaller = LEFT",
        { width - 230.f, 570.f }, 13);

    drawText("Larger = RIGHT",
        { width - 230.f, 590.f }, 13);
}


void Game::drawBSTLevel3()
{
    float width = static_cast<float>(window.getSize().x);

    int target = 20;

    if (bstLeafDeleted)
        target = 30;

    if (bstOneChildDeleted)
        target = 50;

    drawText("STEAL AND COLLAPSE", { width - 230.f, 120.f }, 19);

    drawText("TARGET NODE:", { width - 230.f, 165.f }, 16);
    drawText(to_string(target), { width - 230.f, 190.f }, 23);

    drawText("1. Select the target", { width - 230.f, 230.f }, 15);

    if (bstDeleteSelectedNode == nullptr)
    {
        drawText("Click the target", { width - 230.f, 255.f }, 14);
        drawText("node in the tree.", { width - 230.f, 275.f }, 14);
    }
    else
    {
        drawText("Selected: " + to_string(bstDeleteSelectedNode->value),
            { width - 230.f, 255.f }, 15);

        drawText("2. Choose its case:", { width - 230.f, 290.f }, 15);

        drawButton("LEAF (0 CHILDREN)",
            { width - 230.f, 315.f }, { 190.f, 35.f });

        drawButton("ONE CHILD",
            { width - 230.f, 355.f }, { 190.f, 35.f });

        drawButton("TWO CHILDREN",
            { width - 230.f, 395.f }, { 190.f, 35.f });
    }

    if (bstDeleteAwaitingConfirmation)
    {
        drawText("Successor: " + to_string(bstDeleteSuccessor),
            { width - 230.f, 440.f }, 14);

        drawButton("CONFIRM DELETE",
            { width - 230.f, 475.f }, { 190.f, 35.f });
    }

    drawText(searchResult, { width - 230.f, 525.f }, 13);

    int completed = 0;

    if (bstLeafDeleted)
        completed++;

    if (bstOneChildDeleted)
        completed++;

    if (bstTwoChildrenDeleted)
        completed++;

    drawText("Missions: " + to_string(completed) + "/3",
        { width - 230.f, 555.f }, 15);
}

void Game::drawBSTLevel4()
{
    float width = static_cast<float>(window.getSize().x);

    drawText("RANGE RAID", { width - 230.f, 120.f }, 20);

    if (!rangeQueryStarted)
    {
        drawText("Enter lower limit:", { width - 230.f, 175.f }, 15);

        drawPanel({ width - 230.f, 200.f }, { 190.f, 35.f });
        drawText(rangeLowInput, { width - 220.f, 207.f }, 17);

        drawText("Enter upper limit:", { width - 230.f, 250.f }, 15);

        drawPanel({ width - 230.f, 280.f }, { 190.f, 35.f });
        drawText(rangeHighInput, { width - 220.f, 287.f }, 17);

        drawButton("START RAID",
            { width - 230.f, 335.f }, { 190.f, 40.f });
    }
    else
    {
        drawText("Range: [" + to_string(rangeLow) + ", " +
            to_string(rangeHigh) + "]",
            { width - 230.f, 170.f }, 16);

        if (!rangeQueryFinished && rangeCurrentNode != nullptr)
        {
            drawText("Current node:",
                { width - 230.f, 210.f }, 15);

            drawText(to_string(rangeCurrentNode->data),
                { width - 230.f, 235.f }, 22);

            drawText("Choose an action:",
                { width - 230.f, 280.f }, 15);

            drawButton("EXPLORE BOTH",
                { width - 230.f, 315.f }, { 190.f, 35.f });

            drawButton("SKIP LEFT",
                { width - 230.f, 355.f }, { 190.f, 35.f });

            drawButton("SKIP RIGHT",
                { width - 230.f, 395.f }, { 190.f, 35.f });
        }
        else if (rangeQueryFinished)
        {
            drawText("RAID COMPLETE!",
                { width - 230.f, 220.f }, 18);

            string values = "Values: ";

            for (int i = 0; i < rangeResultCount; i++)
            {
                values += to_string(rangeResults[i]);

                if (i < rangeResultCount - 1)
                    values += ", ";
            }

            if (rangeResultCount == 0)
                values += "None";

            drawText(values, { width - 230.f, 260.f }, 14);
        }

        drawText("Visited: " + to_string(rangeNodesVisited),
            { width - 230.f, 455.f }, 14);

        drawText("Pruned: " + to_string(rangeSubtreesPruned),
            { width - 230.f, 480.f }, 14);

        drawText("Correct: " + to_string(rangeCorrectDecisions),
            { width - 230.f, 505.f }, 14);

        drawText("Mistakes: " + to_string(rangeWrongDecisions),
            { width - 230.f, 530.f }, 14);
    }

    drawText(searchResult, { width - 230.f, 560.f }, 12);
}

void Game::drawBSTLevel5()
{
    float width = static_cast<float>(window.getSize().x);

    drawText("THE LAZY", { width - 230.f, 120.f }, 21);
    drawText("ARCHITECT", { width - 230.f, 145.f }, 21);

    // PHASE 1 - BUILD THE DEGENERATE BST
    if (!bstLevel5BuildComplete)
    {
        drawText("PHASE 1: BUILD", { width - 230.f, 180.f }, 15);

        drawText("INSERTED: " +
            to_string(bstLevel5NextValue) + " / 5",
            { width - 230.f, 205.f }, 14);

        // Player has not started the current insertion.
        if (!bstInsertStarted)
        {
            drawText("NEXT VALUE:", { width - 230.f, 245.f }, 14);

            drawPanel(
                { width - 230.f, 270.f },
                { 190.f, 40.f });

            drawText(
                searchInput.empty() ? "ENTER VALUE..." : searchInput,
                { width - 220.f, 278.f }, 16);

            drawButton(
                "START INSERTION",
                { width - 230.f, 325.f },
                { 190.f, 40.f });
        }

        // Player is currently navigating the BST.
        else
        {
            drawText(
                "INSERTING: " + to_string(bstInsertValue),
                { width - 230.f, 245.f }, 14);

            drawText("CURRENT NODE:",
                { width - 230.f, 280.f }, 14);

            if (bstInsertCurrentNode != nullptr)
            {
                drawText(
                    to_string(bstInsertCurrentNode->data),
                    { width - 230.f, 305.f }, 22);
            }
            else
            {
                drawText("EMPTY TREE - ROOT",
                    { width - 230.f, 305.f }, 14);
            }

            if (!bstInsertReadyToInsert)
            {
                drawButton("GO LEFT",
                    { width - 230.f, 355.f },
                    { 190.f, 35.f });

                drawButton("GO RIGHT",
                    { width - 230.f, 400.f },
                    { 190.f, 35.f });
            }
            else
            {
                drawText("EMPTY POSITION FOUND!",
                    { width - 230.f, 355.f }, 13);

                drawButton("INSERT HERE",
                    { width - 230.f, 400.f },
                    { 190.f, 35.f });
            }

            drawText(
                "Comparisons: " + to_string(bstInsertComparisons),
                { width - 230.f, 455.f }, 14);
        }

        drawText(searchResult,
            { width - 230.f, 505.f }, 12);
    }

    // PHASE 2 - SEARCH THE DEGENERATE BST
    else
    {
        drawText("PHASE 2: SEARCH",
            { width - 230.f, 180.f }, 15);

        // Search has not started.
        if (!bstSearchStarted && !bstLevel5SearchComplete)
        {
            drawText("FIND TARGET: 50",
                { width - 230.f, 230.f }, 14);

            drawPanel(
                { width - 230.f, 260.f },
                { 190.f, 40.f });

            drawText(
                searchInput.empty() ? "ENTER 50..." : searchInput,
                { width - 220.f, 268.f }, 16);

            drawButton("START SEARCH",
                { width - 230.f, 320.f },
                { 190.f, 40.f });
        }

        // Search is currently happening.
        else if (bstSearchStarted)
        {
            if (bstCurrentNode != nullptr)
            {
                drawText("CURRENT NODE:",
                    { width - 230.f, 235.f }, 14);

                drawText(
                    to_string(bstCurrentNode->data),
                    { width - 230.f, 265.f }, 23);
            }

            drawButton("GO LEFT",
                { width - 230.f, 325.f },
                { 190.f, 38.f });

            drawButton("GO RIGHT",
                { width - 230.f, 375.f },
                { 190.f, 38.f });

            drawText(
                "Comparisons: " + to_string(bstComparisons),
                { width - 230.f, 440.f }, 14);

            drawText(
                "Alarm remaining: " +
                to_string(5 - bstComparisons),
                { width - 230.f, 470.f }, 14);
        }

        // Search has been completed.
        else if (bstLevel5SearchComplete)
        {
            drawText("TARGET FOUND!",
                { width - 230.f, 245.f }, 17);

            drawText(
                "Comparisons: " + to_string(bstComparisons),
                { width - 230.f, 290.f }, 14);

            drawText("Alarm remaining: 0",
                { width - 230.f, 320.f }, 14);

            drawText("A balanced BST could",
                { width - 230.f, 380.f }, 13);

            drawText("find this target in",
                { width - 230.f, 405.f }, 13);

            drawText("fewer comparisons.",
                { width - 230.f, 430.f }, 13);
        }

        drawText(searchResult,
            { width - 230.f, 510.f }, 12);
    }
}

void Game::handleBSTLevel1Click(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);

    // Target input field
    if (isMouseOver(mousePosition, { width - 230.f, 205.f }, { 190.f, 40.f }))
    {
        searchInputActive = true;
    }

    // Start Search
    else if (isMouseOver(mousePosition, { width - 230.f, 260.f }, { 190.f, 38.f }))
    {
        searchInputActive = false;
        startBSTSearch();
    }

    // Go Left
    else if (isMouseOver(mousePosition, { width - 230.f, 310.f }, { 190.f, 38.f }))
    {
        searchInputActive = false;
        moveBSTLeft();
    }

    // Go Right
    else if (isMouseOver(mousePosition, { width - 230.f, 355.f }, { 190.f, 38.f }))
    {
        searchInputActive = false;
        moveBSTRight();
    }
}

void Game::handleBSTLevel2Click(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);

    // BEFORE INSERTION STARTS
    if (!bstInsertStarted)
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 205.f }, { 190.f, 40.f }))
        {
            searchInputActive = true;
        }
        else if (isMouseOver(mousePosition,
            { width - 230.f, 265.f }, { 190.f, 40.f }))
        {
            searchInputActive = false;
            startBSTInsertion();
        }

        return;
    }

    // AFTER INSERTION STARTS

    if (bstInsertReadyToInsert)
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 375.f }, { 190.f, 40.f }))
        {
            confirmBSTInsertion();
        }
    }
    else
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 325.f }, { 190.f, 40.f }))
        {
            moveBSTInsertLeft();
        }
        else if (isMouseOver(mousePosition,
            { width - 230.f, 375.f }, { 190.f, 40.f }))
        {
            moveBSTInsertRight();
        }
    }
}

void Game::handleBSTLevel3Click(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);

    // STEP 1: Select the target node from the tree.
    if (!bstDeleteAwaitingConfirmation &&
        isMouseOver(mousePosition, { 270.f, 100.f },
            { width - 540.f, 470.f }))
    {
        VisualNode* clickedNode = findClickedNode(
            visualRoot, mousePosition);

        if (clickedNode == nullptr)
            return;

        int target = 20;

        if (bstLeafDeleted)
            target = 30;

        if (bstOneChildDeleted)
            target = 50;

        if (clickedNode->value != target)
        {
            searchResult = "Select target " + to_string(target);
            bstDeleteSelectedNode = nullptr;
            return;
        }

        bstDeleteSelectedNode = clickedNode;
        bstDeleteCaseSelected = 0;
        searchResult = "Target selected. Choose its case.";
        return;
    }

    // Do not allow deletion if no target is selected.
    if (bstDeleteSelectedNode == nullptr)
        return;

    int leftChildren = (bstDeleteSelectedNode->left != nullptr) ? 1 : 0;
    int rightChildren = (bstDeleteSelectedNode->right != nullptr) ? 1 : 0;

    int actualCase = leftChildren + rightChildren;

    // STEP 2: Choose the deletion case.
    if (!bstDeleteAwaitingConfirmation)
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 315.f }, { 190.f, 35.f }))
        {
            bstDeleteCaseSelected = 1;
        }
        else if (isMouseOver(mousePosition,
            { width - 230.f, 355.f }, { 190.f, 35.f }))
        {
            bstDeleteCaseSelected = 2;
        }
        else if (isMouseOver(mousePosition,
            { width - 230.f, 395.f }, { 190.f, 35.f }))
        {
            bstDeleteCaseSelected = 3;
        }
        else
        {
            return;
        }

        if (bstDeleteCaseSelected != actualCase + 1)
        {
            searchResult = "Incorrect deletion case. Try again.";
            registerPenalty(1, 25);
            bstDeleteCaseSelected = 0;
            return;
        }

        // Correct case selected.
        bstDeleteAwaitingConfirmation = true;

        if (bstDeleteCaseSelected == 1)
        {
            searchResult = "Correct! This is a leaf node.";
        }
        else if (bstDeleteCaseSelected == 2)
        {
            searchResult = "Correct! This node has one child.";
        }
        else if (bstDeleteCaseSelected == 3)
        {
            // Find inorder successor: leftmost node
            // in the selected node's right subtree.
            VisualNode* successor = bstDeleteSelectedNode->right;

            while (successor->left != nullptr)
            {
                successor = successor->left;
            }

            bstDeleteSuccessor = successor->value;

            searchResult = "Correct! Find the successor.";
        }

        return;
    }

    // STEP 3: Confirm deletion.
    if (isMouseOver(mousePosition,
        { width - 230.f, 475.f }, { 190.f, 35.f }))
    {
        int deletedValue = bstDeleteSelectedNode->value;

        if (bst.deleteValue(deletedValue))
        {
            if (bstDeleteCaseSelected == 1)
            {
                bstLeafDeleted = true;
                searchResult = "Leaf node deleted!";
            }
            else if (bstDeleteCaseSelected == 2)
            {
                bstOneChildDeleted = true;
                searchResult = "One-child node deleted!";
            }
            else if (bstDeleteCaseSelected == 3)
            {
                bstTwoChildrenDeleted = true;

                searchResult = "Deleted! Successor was " +
                    to_string(bstDeleteSuccessor);
            }

            rebuildVisualTree();
            positionGameplayTree();

            bstDeleteSelectedNode = nullptr;
            bstDeleteCaseSelected = 0;
            bstDeleteAwaitingConfirmation = false;
            bstDeleteSuccessor = -1;

            bstLevelSuccess = bstLeafDeleted &&
                bstOneChildDeleted &&
                bstTwoChildrenDeleted;
        }
    }
}

void Game::handleBSTLevel4Click(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);

    // BEFORE STARTING THE RAID
    if (!rangeQueryStarted)
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 200.f }, { 190.f, 35.f }))
        {
            rangeLowInputActive = true;
            rangeHighInputActive = false;
        }
        else if (isMouseOver(mousePosition,
            { width - 230.f, 280.f }, { 190.f, 35.f }))
        {
            rangeHighInputActive = true;
            rangeLowInputActive = false;
        }
        else if (isMouseOver(mousePosition,
            { width - 230.f, 335.f }, { 190.f, 40.f }))
        {
            rangeLowInputActive = false;
            rangeHighInputActive = false;

            startRangeRaid();
        }

        return;
    }

    // AFTER STARTING THE RAID
    if (rangeQueryFinished)
        return;

    if (isMouseOver(mousePosition,
        { width - 230.f, 315.f }, { 190.f, 35.f }))
    {
        handleRangeDecision(3);
    }
    else if (isMouseOver(mousePosition,
        { width - 230.f, 355.f }, { 190.f, 35.f }))
    {
        handleRangeDecision(1);
    }
    else if (isMouseOver(mousePosition,
        { width - 230.f, 395.f }, { 190.f, 35.f }))
    {
        handleRangeDecision(2);
    }
}

void Game::handleBSTLevel5Click(Vector2i mousePosition)
{
    float width = static_cast<float>(window.getSize().x);

    // =====================================
    // PHASE 1 - BUILD THE DEGENERATE BST
    // =====================================

    if (!bstLevel5BuildComplete)
    {
        // Player has not started the insertion.
        if (!bstInsertStarted)
        {
            if (isMouseOver(mousePosition,
                { width - 230.f, 270.f }, { 190.f, 40.f }))
            {
                searchInputActive = true;
            }

            else if (isMouseOver(mousePosition,
                { width - 230.f, 325.f }, { 190.f, 40.f }))
            {
                searchInputActive = false;

                if (searchInput.empty())
                {
                    searchResult = "Enter the next value.";
                    return;
                }

                int value = stoi(searchInput);

                int expected =
                    bstLevel5Values[bstLevel5NextValue];

                if (value != expected)
                {
                    searchResult =
                        "Next required value: " +
                        to_string(expected);

                    searchInput = "";
                    return;
                }

                // Start normal BST insertion navigation.
                startBSTInsertion();
            }
        }

        // Player is navigating the insertion path.
        else
        {
            if (bstInsertReadyToInsert)
            {
                if (isMouseOver(mousePosition,
                    { width - 230.f, 400.f }, { 190.f, 35.f }))
                {
                    confirmBSTInsertion();
                }
            }
            else
            {
                if (isMouseOver(mousePosition,
                    { width - 230.f, 355.f }, { 190.f, 35.f }))
                {
                    moveBSTInsertLeft();
                }

                else if (isMouseOver(mousePosition,
                    { width - 230.f, 400.f }, { 190.f, 35.f }))
                {
                    moveBSTInsertRight();
                }
            }
        }

        return;
    }

    // =====================================
    // PHASE 2 - SEARCH THE DEGENERATE BST
    // =====================================

    // Start the search.
    if (!bstSearchStarted && !bstLevel5SearchComplete)
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 260.f }, { 190.f, 40.f }))
        {
            searchInputActive = true;
        }

        else if (isMouseOver(mousePosition,
            { width - 230.f, 320.f }, { 190.f, 40.f }))
        {
            searchInputActive = false;

            if (searchInput.empty())
            {
                searchResult = "Enter target 50.";
                return;
            }

            int target = stoi(searchInput);

            if (target != 50)
            {
                searchResult = "The target is 50!";
                searchInput = "";
                return;
            }

            startBSTSearch();

            searchInput = "";
        }

        return;
    }

    // Continue searching by choosing directions.
    if (bstSearchStarted)
    {
        if (isMouseOver(mousePosition,
            { width - 230.f, 325.f }, { 190.f, 38.f }))
        {
            moveBSTLeft();
        }

        else if (isMouseOver(mousePosition,
            { width - 230.f, 375.f }, { 190.f, 38.f }))
        {
            moveBSTRight();
        }

        // The player has found 50.
        if (bstLevelSuccess)
        {
            bstLevel5SearchComplete = true;

            searchResult =
                "Found 50 after " +
                to_string(bstComparisons) +
                " comparisons!";
        }
    }
}

VisualNode* Game::findClickedNode(VisualNode* node, Vector2i mousePosition)
{
    if (node == nullptr)
        return nullptr;

    float dx = node->position.x - mousePosition.x;
    float dy = node->position.y - mousePosition.y;

    // Check whether the mouse clicked this node.
    if (dx * dx + dy * dy <= 25.f * 25.f)
        return node;

    // Search the left subtree.
    VisualNode* found = findClickedNode(node->left, mousePosition);

    if (found != nullptr)
        return found;

    // Search the right subtree.
    return findClickedNode(node->right, mousePosition);
}

void Game::startBSTInsertion()
{
    if (searchInput.empty())
    {
        searchResult = "Enter a value first.";
        return;
    }

    bstInsertValue = stoi(searchInput);

    // Check for duplicates.
    int path[100];
    int pathLength = 0;

    if (bst.search(bstInsertValue, path, &pathLength))
    {
        searchResult = "Duplicates are not allowed!";
        searchInput = "";
        return;
    }

    bstInsertCurrentNode = bst.getRoot();
    bstInsertParentNode = nullptr;

    bstInsertComparisons = 0;
    bstInsertStarted = true;
    bstInsertReadyToInsert = false;
    bstInsertLeft = false;

    // Special case: the tree is empty.
    if (bstInsertCurrentNode == nullptr)
    {
        bstInsertReadyToInsert = true;
        searchResult = "Empty tree! Insert this value as the root.";
    }
    else
    {
        searchResult = "Compare with the root. Choose LEFT or RIGHT.";
    }

    searchInput = "";
}

void Game::moveBSTInsertLeft()
{
    if (!bstInsertStarted || bstInsertReadyToInsert ||
        bstInsertCurrentNode == nullptr)
    {
        return;
    }

    // The value must be smaller to go left.
    if (bstInsertValue >= bstInsertCurrentNode->data)
    {
        searchResult = "Wrong direction! Choose RIGHT.";
        registerPenalty(1, 25);
        return;
    }

    bstInsertComparisons++;

    bstInsertParentNode = bstInsertCurrentNode;
    bstInsertLeft = true;

    if (bstInsertCurrentNode->left == nullptr)
    {
        bstInsertReadyToInsert = true;
        searchResult = "Correct! Empty left position found.";
    }
    else
    {
        bstInsertCurrentNode = bstInsertCurrentNode->left;
        searchResult = "Correct! Now compare with " +
            to_string(bstInsertCurrentNode->data);
    }
}

void Game::moveBSTInsertRight()
{
    if (!bstInsertStarted || bstInsertReadyToInsert ||
        bstInsertCurrentNode == nullptr)
    {
        return;
    }

    // The value must be greater to go right.
    if (bstInsertValue <= bstInsertCurrentNode->data)
    {
        searchResult = "Wrong direction! Choose LEFT.";
        registerPenalty(1, 25);
        return;
    }

    bstInsertComparisons++;

    bstInsertParentNode = bstInsertCurrentNode;
    bstInsertLeft = false;

    if (bstInsertCurrentNode->right == nullptr)
    {
        bstInsertReadyToInsert = true;
        searchResult = "Correct! Empty right position found.";
    }
    else
    {
        bstInsertCurrentNode = bstInsertCurrentNode->right;
        searchResult = "Correct! Now compare with " +
            to_string(bstInsertCurrentNode->data);
    }
}

void Game::confirmBSTInsertion()
{
    if (!bstInsertStarted || !bstInsertReadyToInsert)
    {
        return;
    }

    // If the tree is empty, insert the first value as root.
    if (bst.getRoot() == nullptr)
    {
        bst.insert(bstInsertValue);
    }
    else
    {
        if (bstInsertParentNode == nullptr)
        {
            return;
        }

        Node* newNode = new Node(bstInsertValue);

        if (bstInsertLeft)
        {
            bstInsertParentNode->left = newNode;
        }
        else
        {
            bstInsertParentNode->right = newNode;
        }
    }

    rebuildVisualTree();
    positionGameplayTree();

    // SPECIAL PROGRESSION FOR LEVEL 5
    if (selectedAct == 2 && selectedLevel == 5)
    {
        bstLevel5NextValue++;

        bstInsertStarted = false;
        bstInsertReadyToInsert = false;
        bstInsertCurrentNode = nullptr;
        bstInsertParentNode = nullptr;

        bstLevelSuccess = false;

        if (bstLevel5NextValue == 5)
        {
            bstLevel5BuildComplete = true;

            searchResult =
                "Corridor complete! Now search for 50.";
        }
        else
        {
            int nextValue = bstLevel5Values[bstLevel5NextValue];

            searchResult =
                "Inserted successfully! Next value: " +
                to_string(nextValue);
        }
    }
    else
    {
        // Normal Level 2 behaviour.
        searchResult = "Successfully inserted " +
            to_string(bstInsertValue) + "!";

        bstLevelSuccess = true;

        bstInsertStarted = false;
        bstInsertReadyToInsert = false;
        bstInsertCurrentNode = nullptr;
        bstInsertParentNode = nullptr;
    }
}

void Game::resetBSTInsertion()
{
    searchInput = "";
    searchResult = "";

    searchInputActive = false;

    bstInsertCurrentNode = nullptr;
    bstInsertParentNode = nullptr;

    bstInsertValue = -1;
    bstInsertComparisons = 0;

    bstInsertStarted = false;
    bstInsertReadyToInsert = false;
    bstInsertLeft = false;

    bstLevelSuccess = false;
}



void Game::createEndlessChallenge()
{
    // Give the player a random number. They must decide what operation
    // keeps the AVL set correct: insert a missing value or delete an
    // existing value.
    endlessPendingValue = randomGenerator.nextInt(10, 99);

    bool valueAlreadyExists = false;
    for (int i = 0; i < endlessValueCount; ++i)
    {
        if (endlessValues[i] == endlessPendingValue)
        {
            valueAlreadyExists = true;
            break;
        }
    }

    // Existing value -> DELETE. Missing value -> INSERT.
    endlessPendingInsert = !valueAlreadyExists;

    endlessInput.clear();
    endlessMessage = "Decide what to do with the number below.";
    endlessChallengeActive = true;
    endlessOperationTimer = 0.f;
}

void Game::submitEndlessAnswer(bool chooseInsert)
{
    if (!endlessActive || !endlessChallengeActive)
        return;

    // The player must choose the correct operation for this number.
    if (chooseInsert != endlessPendingInsert)
    {
        endlessAlarm++;
        endlessMessage = "Wrong choice! " +
            string(endlessPendingInsert ? "This number is missing: INSERT it." :
                "This number already exists: DELETE it.") +
            " Alarm " + to_string(endlessAlarm) + " / 5.";

        if (endlessAlarm >= 5)
        {
            stopEndlessMode();
            return;
        }

        createEndlessChallenge();
        return;
    }

    string rotationMessage;
    if (endlessPendingInsert)
    {
        if (endlessValueCount >= 250)
        {
            endlessAlarm++;
            endlessMessage = "Tree capacity reached. Alarm increased.";
        }
        else
        {
            avlTree.insert(endlessPendingValue);
            endlessValues[endlessValueCount++] = endlessPendingValue;
            rotationMessage = avlTree.getLastRotation();
            endlessScore += 15;
            endlessOperations++;
            endlessMessage = "Correct insertion. ";
        }
    }
    else
    {
        avlTree.remove(endlessPendingValue);
        int foundIndex = -1;
        for (int i = 0; i < endlessValueCount; ++i)
            if (endlessValues[i] == endlessPendingValue) { foundIndex = i; break; }

        if (foundIndex >= 0)
        {
            for (int i = foundIndex; i < endlessValueCount - 1; ++i)
                endlessValues[i] = endlessValues[i + 1];
            endlessValueCount--;
        }

        rotationMessage = avlTree.getLastRotation();
        endlessScore += 20;
        endlessOperations++;
        endlessMessage = "Correct deletion. ";
    }

    if (!rotationMessage.empty())
        endlessMessage += rotationMessage + ".";
    else
        endlessMessage += "The AVL tree remained balanced.";

    if (!avlTree.isBalanced())
    {
        endlessAlarm++;
        endlessMessage += " Balance check failed; alarm increased.";
    }

    rebuildAVLVisualTree();
    endlessInput.clear();

    if (endlessAlarm >= 5)
    {
        stopEndlessMode();
        return;
    }
    createEndlessChallenge();
}

void Game::startEndlessMode()
{
    avlTree.reset();
    endlessValueCount = 0;
    endlessElapsed = 0.f;
    endlessOperationTimer = 0.f;
    endlessOperationInterval = 7.f;
    endlessScore = 0;
    endlessOperations = 0;
    endlessAlarm = 0;
    endlessPendingValue = -1;
    endlessInput.clear();
    endlessChallengeActive = false;
    endlessMessage = "Complete the requested AVL insertions and deletions.";
    campaignRandomSeed = static_cast<unsigned int>(randomGenerator.nextInt(1, 2147483000));
    randomGenerator.setSeed(campaignRandomSeed);
    endlessActive = true;
    endlessClock.restart();
    rebuildAVLVisualTree();
    currentScreen = ENDLESS_SCREEN;
    createEndlessChallenge();
}

void Game::stopEndlessMode()
{
    if (!endlessActive)
        return;

    endlessActive = false;
    endlessChallengeActive = false;

    int survivalBonus = static_cast<int>(endlessElapsed) * 2;
    endlessScore += survivalBonus;

    if (endlessScore > endlessBestScore)
    {
        endlessBestScore = endlessScore;
    }

    ofstream endlessFile("endless_scores.txt", ios::app);
    if (endlessFile)
    {
        endlessFile << static_cast<int>(endlessElapsed) << " "
            << endlessScore << " "
            << endlessOperations << " "
            << campaignRandomSeed << endl;
    }

    endlessMessage = "Run ended. Survival: " +
        to_string(static_cast<int>(endlessElapsed)) +
        " sec | Score: " + to_string(endlessScore);

    rebuildAVLVisualTree();
}


string Game::getCurrentLevelHint() const
{
    if (selectedAct == 1)
    {
        if (selectedLevel == 1) return "Preorder:\nROOT, LEFT, RIGHT.";
        if (selectedLevel == 2) return "First preorder value is ROOT.\nInorder splits LEFT and RIGHT.";
        if (selectedLevel == 3) return "Height = number of levels.\nDiameter = longest path\nin number of nodes.";
        if (selectedLevel == 4) return "LCA = lowest shared ancestor.\nTrace ROOT to the target\nfor its path.";
        return "Mirror: swap LEFT and RIGHT\nat every node.";
    }
    if (selectedAct == 2)
    {
        if (selectedLevel == 1) return "Compare target: smaller = LEFT,\nlarger = RIGHT.";
        if (selectedLevel == 2) return "Compare at each node until\nyou find an empty child.";
        if (selectedLevel == 3) return "Leaf: 0 children. One-child: 1.\nTwo-child: use inorder successor.";
        if (selectedLevel == 4) return "Below range: prune LEFT.\nAbove: prune RIGHT.\nInside: inspect both sides.";
        return "Sorted inserts can skew a BST.\nCompare each value and choose\nthe correct side.";
    }
    if (selectedAct == 3)
    {
        if (selectedLevel == 1) return "BF = height(LEFT) - height(RIGHT).\nValid factors: -1, 0, +1.";
        if (selectedLevel == 2) return "RR needs LEFT rotation.\nLL needs RIGHT rotation.";
        if (selectedLevel == 3) return "LR: LEFT on child, then RIGHT\non root. RL is the opposite.";
        if (selectedLevel == 4) return "Insert/delete like a BST, then\nrebalance ancestors up to root.";
        return "Kth uses subtree sizes. Rank\ncounts values <= x. Range count\ncounts values in [low, high].";
    }
    if (selectedAct == 4)
    {
        if (selectedLevel == 1 || selectedLevel == 2) return "Max Heap: each parent must be\ngreater than or equal to\nboth children.";
        if (selectedLevel == 3 || selectedLevel == 4) return "Swap ROOT with LAST. Remove LAST.\nThen swap with the LARGER child.";
        return "Build a Max Heap, then move\neach maximum to the sorted region.";
    }
    return "Read the mission and complete the displayed task.";
}

void Game::drawSettings()
{
    float cx = static_cast<float>(window.getSize().x) / 2.f;
    drawCenteredText("SETTINGS", 105.f, 42);
    drawButton(string("ANIMATIONS: ") + (settings.animationsEnabled ? "ON" : "OFF"),
        { cx - 150.f, 220.f }, { 300.f, 55.f });
    drawButton(string("HINTS: ") + (settings.hintsEnabled ? "ON" : "OFF"),
        { cx - 150.f, 295.f }, { 300.f, 55.f });
    string speed = settings.animationSpeed == 0 ? "SLOW" :
        (settings.animationSpeed == 1 ? "NORMAL" : "FAST");
    drawButton("ANIMATION SPEED: " + speed,
        { cx - 150.f, 370.f }, { 300.f, 55.f });
    drawButton("BACKGROUND DIM: " + to_string(settings.backgroundDim),
        { cx - 150.f, 445.f }, { 300.f, 55.f });
    drawButton("BACK / SAVE", { 30.f, 600.f }, { 150.f, 50.f });
}

void Game::drawEndlessMode()
{
    drawCenteredText("ENDLESS AVL CHALLENGE", 35.f, 32);
    drawText("SURVIVAL: " + to_string(static_cast<int>(endlessElapsed)) + " sec",
        { 30.f, 85.f }, 17);
    drawText("SCORE: " + to_string(endlessScore) + "    CORRECT TASKS: " +
        to_string(endlessOperations), { 30.f, 112.f }, 16);
    drawText("ALARM: " + to_string(endlessAlarm) + " / 5",
        { 30.f, 140.f }, 16);
    drawText("TIME LEFT: " +
        to_string(static_cast<int>(endlessOperationInterval - endlessOperationTimer)) +
        " sec", { 30.f, 168.f }, 15);

    drawPanel({ 20.f, 205.f },
        { static_cast<float>(window.getSize().x) - 40.f, 325.f });
    drawText("YOUR AVL TREE", { 40.f, 218.f }, 20);
    renderer.drawTree(window, avlVisualRoot);

    drawPanel({ 20.f, 545.f },
        { static_cast<float>(window.getSize().x) - 40.f, 135.f });
    drawText(endlessMessage, { 35.f, 555.f }, 15);
    drawText("RANDOM NUMBER: " + to_string(endlessPendingValue),
        { 35.f, 590.f }, 20);

    drawButton("INSERT INTO AVL", { 285.f, 585.f }, { 190.f, 45.f });
    drawButton("REMOVE FROM AVL", { 495.f, 585.f }, { 205.f, 45.f });
    drawButton("END RUN / MENU", { 30.f, 630.f }, { 190.f, 42.f });
}
