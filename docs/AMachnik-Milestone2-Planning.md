> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→ Age of Civilization
  
**What does your program currently do? (1–3 sentences)**   
→ Age of Civilization is a turn-based civilization simulator that generates randomized worlds and allows the player to observe and influence the development of a civilization. The civilization autonomously gathers resources, grows its population, expands its territory, and constructs buildings based on its needs.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→ Procedural world generation, multiple world sizes, colored terrain, menu navigation, population growth and decline, resource production and consumption, territorial expansion, autonomous construction, resource buildings, storage capacity, and turn event reporting. Random environmental events is my newest addition (12/3).
  
**What is NOT working or incomplete?**   
→ Resource production / consumption still requires balance fixes. Territorial expansion needs improvement, and an enemy civilization needs to be completed (with combat and civilization advancement). Resource balancing is next on my list, and then I will add the second civilization.
  
**What feels confusing or messy in your code?**   
→ The Civilization class is enormous. Additional systems continue to be added to this class. Functions contain multiple responsibilities, and there is duplicated / unnecessary code from previous fixes.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→ Random World Events & Environmental Interactions
  
**What does this feature do?**   
→ Introduces randomized environmental events (droughts, wildfires, & earthquakes). Each event affects civilization statistics differently and introduces unpredictable challenges during the simulation.
  
**Why is this feature important?**   
→ It prevents civilization from becoming completely predictable and creates a challenge that the civilization must overcome. It also allowed me to implement inheritance and polymorphism
  
---
### Feature 2  
**Name:**   
→ Multiple Civilizations & Enemy AI Foundation
  
**What does this feature do?**   
→ Introduces additional civilizations to the world. Each civilization will maintain their own statistics, resources, population, buildings, and territory. This will allow and AI civilization to develop independently from the player.
  
**Why is this feature important?**   
→ Multiple civilization would allow for territorial competition in the world. I hope to introduce military development and combat between the player's civilization and the AI civilization. This would be a fundamental part of my Week 3 plan.
  
---
  
### Feature 3 (optional)  
**Name:**   
→ Civilization Development & Resource Balancing
  
**What does this feature do?**   
→ Improve the relationship between population, housing, resource production, consumption, construction, storage, and expansion. It also prepares the civilization for a player intervention system.
  
**Why is this feature important?**   
→ The civilization needs a functional / balanced economy to develop. Without this balance, the civilization is just an visual addition simulator with no challenge.
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→ The WorldEvent class was added with three derived classes (Drought, Wildfire, & Earthquake). I hope to also add enemy AI, which would be another class added.
  
**Will you modify any existing classes? How?**   
→ The Civilization class will be modified in order to tweak the environmental events and civilization development. The Game class would also need to be modified if I were to add multiple civilizations.
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→ Vectors will continue to store world tiles and event messages. I would also use vectors of Civilization objects to manage multiple civilizations. Pointers will also be used to manage created world event objects and demonstrate polymorphism
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts → The main menu is displayed
2. User chooses → The player starts a new game & selects a world size
3. Program responds → The program generates a randomized world, initializes a civilization randomly in the world, and displays the world and civilization statistics.
4. Loop/next step → The player advances turns, allowing the civilization to gather resources, grow, build buildings, expand territory, and possible experience a random environmental event. The player can continue the sim or return to the main menu.
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→ Improve the organization of civilization statistics, resource storage info, and turn event messages so that the player can easily see what happened from turn-to-turn
  
- Better error handling:   
→ Maintain menu input validation and prevent population and resource stats from becoming negative or passing the set limits
  
- Improved menu/navigation:   
→ Maintain consistent navigation between the main menu, world size selection, and the simulation.
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→ It's the resource balancing. Resource production, consumption, population growth, construction, and environmental events all affect the other systems. It's been challenging to try to find the right numbers, and the math, to balance these out evenly.
  
**What is your plan if you get stuck?**   
→ Break the problem into smaller tasks, isolate the affected functions, individual tests, and breakpoints!
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→ Object-oriented programming. Inheritance, abstraction, and polymorphism.
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→ Work on my WorldEvent base class. Use virtual functions and implement classes that override those functions. Practice with pointers to manage derived objects and test how different events can execute their own behavior through one interface.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [ ]   Balance Resource Production / Consumption
- [ ]   Improve Territorial Expansion
- [ ]   Implement Multiple Civilization (Enemy Civ AI)
- [ ]   Implement the "GODUS" Belief System
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.