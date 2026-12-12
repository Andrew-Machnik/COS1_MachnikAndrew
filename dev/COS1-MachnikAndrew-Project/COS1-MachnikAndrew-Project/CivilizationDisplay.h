#pragma once

class Civilization;
class World;

// Civilization Display Class
class CivilizationDisplay
{
public:
    // Civilization statistics
    static void Display(
        const Civilization& civilization);

    static void DisplayComparison(
        const Civilization& civilization,
        const Civilization& enemy,
        const World& world);

    // Turn events
    static void DisplayEvents(
        const Civilization& civilization);

    static void DisplayCompactEvents(
        const Civilization& civilization);
};