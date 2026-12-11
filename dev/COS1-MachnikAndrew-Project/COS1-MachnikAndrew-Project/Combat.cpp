#include "Combat.h"
#include <algorithm>
#include <functional>
#include <iostream>
#include <random>

// Generate military dice rolls
std::vector<int> Combat::RollDice(int units) const
{
    std::vector<int> rolls;

    if (units <= 0)
        return rolls;

    // Determine available dice
    int diceCount = std::min(units, maximumDice);

    // Generate random dice values
    static std::random_device rd;
    static std::mt19937 generator(rd());

    std::uniform_int_distribution<int> dice(1, diceSides);

    for (int i = 0; i < diceCount; i++)
    {
        rolls.push_back(dice(generator));
    }

    // Sort highest to lowest
    std::sort(
        rolls.begin(),
        rolls.end(),
        std::greater<int>());

    return rolls;
}

// Compare military dice rolls
CombatResult Combat::CompareRolls(
    const std::vector<int>& attackerRolls,
    const std::vector<int>& defenderRolls) const
{
    CombatResult result;

    result.attackerRolls = attackerRolls;
    result.defenderRolls = defenderRolls;

    // Check available attacking units
    if (attackerRolls.empty())
    {
        result.outcome = CombatOutcome::NoBattle;
        return result;
    }

    // Check undefended territory
    if (defenderRolls.empty())
    {
        result.outcome = CombatOutcome::AttackerVictory;
        return result;
    }

    // Determine number of comparisons
    int comparisons = static_cast<int>(
        std::min(
            attackerRolls.size(),
            defenderRolls.size()));

    // Calculate military casualties
    for (int i = 0; i < comparisons; i++)
    {
        if (attackerRolls[i] > defenderRolls[i])
        {
            result.defenderLosses++;
        }
        else
        {
            result.attackerLosses++;
        }
    }

    // Determine battle outcome
    if (result.attackerLosses < result.defenderLosses)
    {
        result.outcome = CombatOutcome::AttackerVictory;
    }
    else if (result.defenderLosses < result.attackerLosses)
    {
        result.outcome = CombatOutcome::DefenderVictory;
    }
    else
    {
        result.outcome = CombatOutcome::Stalemate;
    }

    return result;
}

// Resolve military combat
CombatResult Combat::ResolveBattle(
    int attackerUnits,
    int defenderUnits) const
{
    if (attackerUnits <= 0)
        return CombatResult{};

    // Generate combat rolls
    std::vector<int> attackerRolls =
        RollDice(attackerUnits);

    std::vector<int> defenderRolls =
        RollDice(defenderUnits);

    // Calculate battle results
    return CompareRolls(
        attackerRolls,
        defenderRolls);
}

// Display combat results
void Combat::DisplayResults(
    const CombatResult& result) const
{
    std::cout << "\n========================================\n";
    std::cout << "           MILITARY COMBAT\n";
    std::cout << "========================================\n";

    // Display attacking dice
    std::cout << "Attacker Rolls: ";

    for (int roll : result.attackerRolls)
    {
        std::cout << "[" << roll << "] ";
    }

    // Display defending dice
    std::cout << "\nDefender Rolls: ";

    for (int roll : result.defenderRolls)
    {
        std::cout << "[" << roll << "] ";
    }

    // Display individual comparisons
    int comparisons = static_cast<int>(
        std::min(
            result.attackerRolls.size(),
            result.defenderRolls.size()));

    if (comparisons > 0)
    {
        std::cout << "\n\n--- DICE COMPARISONS ---\n";
    }

    for (int i = 0; i < comparisons; i++)
    {
        std::cout << result.attackerRolls[i]
            << " vs " << result.defenderRolls[i]
            << " | ";

        if (result.attackerRolls[i] >
            result.defenderRolls[i])
        {
            std::cout << "Defender lost 1 unit.\n";
        }
        else if (result.attackerRolls[i] ==
            result.defenderRolls[i])
        {
            std::cout << "Tie! Defender wins. Attacker lost 1 unit.\n";
        }
        else
        {
            std::cout << "Attacker lost 1 unit.\n";
        }
    }

    // Display military casualties
    std::cout << "\n--- CASUALTIES ---\n";

    std::cout << "Attacker Losses: "
        << result.attackerLosses << '\n';

    std::cout << "Defender Losses: "
        << result.defenderLosses << '\n';

    // Display battle outcome
    std::cout << "\nResult: ";

    switch (result.outcome)
    {
    case CombatOutcome::AttackerVictory:
        std::cout << "Attacker Victory!\n";
        break;

    case CombatOutcome::DefenderVictory:
        std::cout << "Defender Victory!\n";
        break;

    case CombatOutcome::Stalemate:
        std::cout << "Stalemate!\n";
        break;

    case CombatOutcome::NoBattle:
        std::cout << "No available attacking units.\n";
        break;
    }

    std::cout << "========================================\n";
}