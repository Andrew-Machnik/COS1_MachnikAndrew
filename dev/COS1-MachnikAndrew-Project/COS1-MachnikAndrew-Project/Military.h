#pragma once
#include <string>
#include <vector>

class World;
class ResourceSystem;
class ConstructionSystem;
class PopulationSystem;

// Military class
class Military
{
private:
	// Military statistics
	int units;
	int barracks;
	bool constructionActive;

	// Military construction requirements
	static constexpr int woodCost = 100;
	static constexpr int stoneCost = 75;
	static constexpr int populationCost = 10;
	static constexpr int recruitmentAmount = 5;

public:
	Military();

	void Reset();

	// Military construction
	bool CanConstruct(int wood, int stone,
		int population, int houses) const;

	bool BuildBarracks(World& world,
		ResourceSystem& resources,
		ConstructionSystem& construction,
		int ownerID, PopulationSystem& populationSystem,
		std::vector<std::string>& turnEvents);

	void ManageConstruction(World& world,
		ResourceSystem& resources,
		ConstructionSystem& construction,
		int ownerID, PopulationSystem& populationSystem,
		std::vector<std::string>& turnEvents);

	void StartConstruction();
	void CompleteConstruction();
	void UpdateConstruction(const World& world,
		int ownerID,
		std::vector<std::string>& turnEvents);

	// Synchronize captured barracks
	void SynchronizeBarracks(
		const World& world,
		int ownerID);

	// Military management
	void RemoveUnits(int amount);

	// Military access
	int GetUnits() const;
	int GetBarracks() const;
	bool IsConstructionActive() const;

	// Construction cost access
	int GetWoodCost() const;
	int GetStoneCost() const;
	int GetPopulationCost() const;
};