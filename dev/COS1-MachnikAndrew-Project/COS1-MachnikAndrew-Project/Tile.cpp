#include "Tile.h"
#include <string>

// Initialize terrain tile
Tile::Tile()
{
	terrain = Terrain::Grassland;
	building = Building::None;
	ownerID = 0;
	activity = TileActivity::None;
	turnsRemaining = 0;
}

// Return terrain type
Terrain Tile::GetTerrain() const
{
	return terrain;
}

void Tile::SetTerrain(Terrain newTerrain)
{
	terrain = newTerrain;
}

std::string Tile::GetSymbol() const
{
	// Construction symbol
	if (activity == TileActivity::ConstructingHouse ||
		activity == TileActivity::ConstructingFarm ||
		activity == TileActivity::ConstructingLumberMill ||
		activity == TileActivity::ConstructingQuarry ||
		activity == TileActivity::ConstructingWarehouse ||
		activity == TileActivity::ConstructingBarracks)
	{
		return "C ";
	}

	// Completed building symbol
	switch (building)
	{
	case Building::House:
		return "H ";

	case Building::Farm:
		return "F ";

	case Building::LumberMill:
		return "L ";

	case Building::Quarry:
		return "Q ";
	
	case Building::Warehouse:
		return "W ";

	case Building::Barracks:
		return "B ";

	default:
		break;
	}

	switch (terrain)
	{
	case Terrain::Grassland:
		return "__";

	case Terrain::Forest:
		return "||";

	case Terrain::Water:
		return "~~";

	case Terrain::Mountain:
		return "^^";

	default:
		return "??";
	}
}

// Terrain background color
std::string Tile::GetColor() const
{
	// Construction background color
	if (activity == TileActivity::ConstructingHouse ||
		activity == TileActivity::ConstructingFarm ||
		activity == TileActivity::ConstructingLumberMill ||
		activity == TileActivity::ConstructingQuarry ||
		activity == TileActivity::ConstructingWarehouse ||
		activity == TileActivity::ConstructingBarracks)
	{
		return "\033[48;2;230;197;45m";
	}

	/*
	// House background color
	if (building == Building::House)
	{
		return "\033[48;2;156;99;59m";
	}
	*/

	// Completed building background colors
	switch (building)
	{
	case Building::House:
		return "\033[48;2;156;99;59m";

	case Building::Farm:
		return "\033[48;2;190;170;60m";

	case Building::LumberMill:
		return "\033[48;2;120;80;45m";

	case Building::Quarry:
		return "\033[48;2;100;110;125m";

	case Building::Warehouse:
		return "\033[48;2;65;125;160m";

	case Building::Barracks:
		return "\033[48;2;155;165;155m";

	default:
		break;
	}

	switch (terrain)
	{
	case Terrain::Grassland:
		return "\033[48;2;106;168;79m";

	case Terrain::Forest:
		return "\033[48;2;101;67;33m";

	case Terrain::Water:
		return "\033[48;2;40;110;190m";

	case Terrain::Mountain:
		return "\033[48;2;140;140;140m";

	default:
		return "\033[48;2;0;0;0m";
	}
}

// Building access
Building Tile::GetBuilding() const
{
	return building;
}

void Tile::SetBuilding(Building newBuilding)
{
	building = newBuilding;
}

// Ownership access
int Tile::GetOwnerID() const
{
	return ownerID;
}

void Tile::SetOwnerID(int newOwnerID)
{
	ownerID = newOwnerID;
}

// Activity access
TileActivity Tile::GetActivity() const
{
	return activity;
}

void Tile::SetActivity(TileActivity newActivity)
{
	activity = newActivity;
}

// Activity duration
int Tile::GetTurnsRemaining() const
{
	return turnsRemaining;
}

void Tile::SetTurnsRemaining(int turns)
{
	turnsRemaining = turns;
}