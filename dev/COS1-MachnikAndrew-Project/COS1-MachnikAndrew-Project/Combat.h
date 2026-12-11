#pragma once
#include <vector>

// Combat outcome
enum class CombatOutcome
{
    AttackerVictory,
    DefenderVictory,
    Stalemate,
    NoBattle
};

// Combat results
struct CombatResult
{
    std::vector<int> attackerRolls;
    std::vector<int> defenderRolls;

    int attackerLosses = 0;
    int defenderLosses = 0;

    CombatOutcome outcome = CombatOutcome::NoBattle;
};

// Combat Class
class Combat
{
private:
    // Combat requirements
    static constexpr int maximumDice = 5;
    static constexpr int diceSides = 6;

    // Combat calculations
    std::vector<int> RollDice(int units) const;

    CombatResult CompareRolls(
        const std::vector<int>& attackerRolls,
        const std::vector<int>& defenderRolls) const;

public:
    // Resolve combat
    CombatResult ResolveBattle(
        int attackerUnits,
        int defenderUnits) const;

    // Display combat results
    void DisplayResults(
        const CombatResult& result) const;
};