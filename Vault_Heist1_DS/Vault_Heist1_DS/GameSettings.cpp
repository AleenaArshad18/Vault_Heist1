#include "GameSettings.h"
#include <fstream>
bool SettingsManager::load(GameSettings& settings) const
{
 std::ifstream in("game_settings.dat"); if(!in) return false;
 int animations=1,hints=1;
 in >> animations >> hints >> settings.animationSpeed >> settings.backgroundDim;
 if(!in) return false;
 settings.animationsEnabled=animations!=0; settings.hintsEnabled=hints!=0;
 if(settings.animationSpeed<0) settings.animationSpeed=0;
 if(settings.animationSpeed>2) settings.animationSpeed=2;
 if(settings.backgroundDim<0) settings.backgroundDim=0;
 if(settings.backgroundDim>220) settings.backgroundDim=220;
 return true;
}
bool SettingsManager::save(const GameSettings& settings) const
{
 std::ofstream out("game_settings.dat",std::ios::trunc); if(!out) return false;
 out << (settings.animationsEnabled?1:0) << ' ' << (settings.hintsEnabled?1:0) << ' ' << settings.animationSpeed << ' ' << settings.backgroundDim << '\n';
 return static_cast<bool>(out);
}