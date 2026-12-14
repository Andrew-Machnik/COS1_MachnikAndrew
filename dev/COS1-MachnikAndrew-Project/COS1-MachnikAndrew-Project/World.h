#pragma once
#include "Tile.h"
#include <vector>

// World Class
class World
{
private:
	int width;
	int height;

	// Store world tiles
	std::vector<Tile> tiles;

public:
	World(int worldWidth, int worldHeight);

	void Display() const;

	void Generate();

	int CountTerrain(Terrain terrain) const;

	int GetTotalTiles() const;

	void Resize(int worldWidth, int worldHeight);

	// Settlement Placement
	bool PlaceSettlement(int ownerID);

	// Territory management
	int CountTerritory(int ownerID) const;
	bool ExpandTerritory(int ownerID, bool prioritizeGrassland = false);

	bool HasSharedBorder(
		int firstOwnerID,
		int secondOwnerID) const;

	// Territorial conquest
	bool CaptureTerritory(
		int attackerID,
		int defenderID);

	// Building construction
	bool StartHouseConstruction(int ownerID);
	bool StartBarracksConstruction(int ownerID);
	bool StartBuildingConstruction(int ownerID, Building building);
	void UpdateConstruction();
	int CountBuildings(int ownerID, Building building) const;

	// Construction activity access
	bool HasActiveConstruction(
		int ownerID,
		bool militaryConstruction) const;
};