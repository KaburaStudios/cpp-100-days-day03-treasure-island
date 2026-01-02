#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <string_view>

// We want the game to understand you even if you type " Left " or "LEFT".
// So we clean your text:
// 1) remove spaces at the ends
// 2) make everything lowercase
static std::string trim(std::string s) {
  auto not_space = [](unsigned char ch) { return !std::isspace(ch); };

  // left trim
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
  // right trim
  s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
  return s;
}

static std::string to_lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(),
                 [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  return s;
}

static std::string normalize(std::string s) {
  return to_lower(trim(std::move(s)));
}

static std::string ask(std::string_view prompt) {
  std::cout << prompt;
  std::string input;
  std::getline(std::cin, input);
  return normalize(input);
}


int main() {
  // ASCII art (optional). Keep it simple for console.
  std::cout << R"(
*******************************************************************************
          |                   |                  |                     |
 _________|________________.=""_;=.______________|_____________________|_______
|                   |  ,-"_,=""     `"=.|                  |
|___________________|__"=._o`"-._        `"=.______________|___________________
          |                `"=._o`"=._      _`"=._                     |
 _________|_____________________:=._o "=._."_.-="'"=.__________________|_______
|                   |    __.--" , ; `"=._o." ,-"""-._ ".   |
|___________________|_._"  ,. .` ` `` ,  `"-._"-._   ". '__|___________________
          |           |o`"=._` , "` `; .". ,  "-._"-._; ;              |
 _________|___________| ;`-.o`"=._; ." ` '`."\` . "-._ /_______________|_______
|                   | |o ;    `".o`"=._``  '` " ,__.--o;   |
|___________________|_| ;     (#) `-.o `"=._`_.--"_o.-; ;___|___________________
          |           |o ;._    "      `".o|o_.--"    ;o;              |
 _________|___________| ;o`"=._``--.._    ;| ;        ; ;_______________|_______
|                   | |o ;    (#)   `".o`"=._;        ;o;   |
|___________________|_| ;        "      `".o`"=._     ; ;___|___________________
          |           |o ;.--.._    "      `".o|o_.--"    ;o;              |
*******************************************************************************
)";
  std::cout << "Welcome to Treasure Island.\n";
  std::cout << "Your mission is to find the treasure.\n\n";

  // Decision 1
  // Like you're five:
  // You are standing at a path with two directions.
  // If you choose the wrong one, the game ends.
  std::string choice1 =
      ask("You're at a cross road. Where do you want to go? Type 'left' or 'right': ");

  if (choice1 != "left") {
    std::cout << "\nYou fell into a hole. Game Over.\n";
    return 0;
  }

  // Decision 2
  std::string choice2 = ask("\nYou come to a lake. There is an island in the middle of the lake.\n"
                            "Type 'wait' to wait for a boat. Type 'swim' to swim across: ");

  if (choice2 != "wait") {
    std::cout << "\nYou get attacked by trout. Game Over.\n";
    return 0;
  }

  // Decision 3
  std::string choice3 = ask("\nYou arrive at the island unharmed. There is a house with 3 doors.\n"
                            "One red, one yellow and one blue. Which colour do you choose? ");

  if (choice3 == "red") {
    std::cout << "\nIt's a room full of fire. Game Over.\n";
  } else if (choice3 == "blue") {
    std::cout << "\nYou enter a room of beasts. Game Over.\n";
  } else if (choice3 == "yellow") {
    std::cout << "\nYou found the treasure! You Win!\n";
  } else {
    std::cout << "\nYou chose a door that doesn't exist. Game Over.\n";
  }

  return 0;
}
