#pragma once
struct GameSettings{
 bool animationsEnabled = true;
 bool hintsEnabled = true;
 int animationSpeed = 1;
 int backgroundDim = 145;
};


class SettingsManager{
public:
	bool load(GameSettings& settings) const;
	bool save(const GameSettings& settings) const;
};