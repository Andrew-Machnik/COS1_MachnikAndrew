#pragma once
#include <string>

// Terrain types
enum class Terrain
{
	Grassland,
	Forest,
	Water,
	Mountain
};

// Building types
enum class Building
{
	None,
	Settlement,
	House,
	Farm,
	LumberMill,
	Quarry,
	Warehouse,
	Barracks
};

// Terrain actions
enum class TileActivity
{
	None,
	ClearingForest,
	ExcavatingMountain,
	ConstructingHouse,
	ConstructingFarm,
	ConstructingLumberMill,
	ConstructingQuarry,
	ConstructingWarehouse,
	ConstructingBarracks
};

// Tile Class
class Tile
{
private:
	Terrain terrain;

	Building building;
	int ownerID;
	
	TileActivity activity;
	int turnsRemaining;

public:
	Tile();

	Terrain GetTerrain() const;
	void SetTerrain(Terrain newTerrain);

	std::string GetSymbol() const;
	std::string GetColor() const;

	// Building access
	Building GetBuilding() const;
	void SetBuilding(Building newBuilding);

	// Ownership
	int GetOwnerID() const;
	void SetOwnerID(int newOwnerID);

	// Activity access
	TileActivity GetActivity() const;
	void SetActivity(TileActivity newActivity);

	// Activity duration
	int GetTurnsRemaining() const;
	void SetTurnsRemaining(int turns);
};