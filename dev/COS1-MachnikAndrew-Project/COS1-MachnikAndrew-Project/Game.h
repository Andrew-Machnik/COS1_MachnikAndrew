#pragma once
#include "Combat.h"
#include "World.h"
#include "Civilization.h"

// Available game states
enum class GameState
{
	MainMenu,
	Playing,
	Victory,
	Defeat,
	Draw,
	Exit
};

// Game Class
class Game
{
// Game functions
private:
	World world;
	Civilization playerCivilization;
	Civilization enemyCivilization;
	GameState state;
	int turn;

	// Combat system
	Combat combat;

	// Combat turn status
	bool playerAttacked = false;
	bool enemyAttacked = false;

	void ShowMainMenu();
	void ShowGameMenu();
	void StartNewGame();
	void AdvanceTurn();
	void ShowInterventionMenu();

	// Game-ending conditions
	bool CheckGameOutcome();
	void ShowGameOutcome();

	// Military combat
	bool CanAttack(
		const Civilization& attacker,
		const Civilization& defender,
		bool hasAttacked) const;

	void ExecuteAttack(
		Civilization& attacker,
		Civilization& defender,
		bool& hasAttacked);

	void ManageEnemyCombat();

	int GetMenuChoice(int minimum, int maximum);

public:
	Game();

	void Run();
};