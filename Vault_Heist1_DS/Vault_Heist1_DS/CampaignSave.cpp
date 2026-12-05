#include "CampaignSave.h"
#include <fstream>
#include <string>
bool CampaignSave::load(int stars[4][5], int scores[4][5], bool completed[4][5], bool actUnlocked[4], bool levelUnlocked[4][5], int& totalScore, bool& finalVaultUnlocked, int& currentAct, int& currentLevel, unsigned int& randomSeed) const
{
 std::ifstream in("campaign_progress.dat"); if (!in) return false;
 std::string header; in >> header; if (header != "VAULT_HEIST_SAVE_V1") return false;
 in >> totalScore >> finalVaultUnlocked >> currentAct >> currentLevel >> randomSeed; if (!in) return false;
 for (int a=0;a<4;++a) in >> actUnlocked[a];
 for (int a=0;a<4;++a) for (int l=0;l<5;++l) in >> levelUnlocked[a][l];
 for (int a=0;a<4;++a) for (int l=0;l<5;++l) in >> completed[a][l] >> stars[a][l] >> scores[a][l];
 return static_cast<bool>(in);
}
bool CampaignSave::save(const int stars[4][5], const int scores[4][5], const bool completed[4][5], const bool actUnlocked[4], const bool levelUnlocked[4][5], int totalScore, bool finalVaultUnlocked, int currentAct, int currentLevel, unsigned int randomSeed) const
{
 std::ofstream out("campaign_progress.dat",std::ios::trunc); if (!out) return false;
 out << "VAULT_HEIST_SAVE_V1\n" << totalScore << ' ' << finalVaultUnlocked << ' ' << currentAct << ' ' << currentLevel << ' ' << randomSeed << '\n';
 for(int a=0;a<4;++a) out << actUnlocked[a] << ' '; out << '\n';
 for(int a=0;a<4;++a){for(int l=0;l<5;++l) out << levelUnlocked[a][l] << ' '; out << '\n';}
 for(int a=0;a<4;++a) for(int l=0;l<5;++l) out << completed[a][l] << ' ' << stars[a][l] << ' ' << scores[a][l] << '\n';
 return static_cast<bool>(out);
}