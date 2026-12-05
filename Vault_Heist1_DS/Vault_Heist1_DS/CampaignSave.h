#pragma once
class CampaignSave
{
public:
 bool load(int stars[4][5], int scores[4][5], bool completed[4][5], bool actUnlocked[4], bool levelUnlocked[4][5], int& totalScore, bool& finalVaultUnlocked, int& currentAct, int& currentLevel, unsigned int& randomSeed) const;
 bool save(const int stars[4][5], const int scores[4][5], const bool completed[4][5], const bool actUnlocked[4], const bool levelUnlocked[4][5], int totalScore, bool finalVaultUnlocked, int currentAct, int currentLevel, unsigned int randomSeed) const;
};