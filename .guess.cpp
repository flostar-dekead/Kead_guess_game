#include <cctype>
#include <iostream>
#include <random>
#include <unistd.h>

#define red "\033[1;31m"
#define green "\033[1;32m"
#define yellow "\033[1;33m"
#define mangenta "\033[1;35m"
#define cyan "\033[1;36m"
#define reset "\033[1;0m"

using namespace std;

mt19937 gen(random_device{}());

void display(int, int, int);
int computer(int, int, int);
int player_value(int, int);

int main() {
  int rounds = 1;
  int level;
  int comp, player;
  int cs = 0, ps = 0;

  cout << mangenta << "choose level::\n"
       << yellow << "1. Easy\n2. Normal\n3. Hard\n"
       << reset;
  level = player_value(1, 3);

  do {
    display(ps, cs, rounds);

    cout << yellow << "\nEnter number from 0 to 9!!\n" << reset;
    player = player_value(0, 9);

    cout << cyan << "System Guess..." << reset << endl;
    comp = computer(player, 2, level);
    sleep(2);

    cout << green << "\nDeclared :" << player << " || Guessed :" << comp
         << reset << endl
         << endl;

    if (player == comp) {
      cs++;
    } else if (player != comp) {
      ps++;
    }

    comp = computer(player, 1, level);
    cout << cyan << "\nSystem Declaration..." << reset << endl;
    sleep(2);

    cout << yellow << "Enter number from 0 to 9!!\n" << reset;

    player = player_value(0, 9);

    cout << green << "\nDeclared :" << comp << " || Guessed :" << player
         << reset << endl
         << endl;
    sleep(4);

    if (player == comp) {
      ps++;
    } else if (player != comp) {
      cs++;
    }
    rounds++;
  } while (rounds < 4);

  cout << green << "\nFINAL SCORES :\n"
       << yellow << "Player :" << ps << mangenta << " ||" << cyan
       << " System :" << cs << reset << endl
       << endl;

  if (cs > ps) {
    cout << cyan << "System wins..." << reset << endl;
  } else if (cs < ps) {
    cout << yellow << "Player wins..." << reset << endl;
  } else {
    cout << mangenta << "Draw..." << reset << endl;
  }

  return 0;
}

void display(int p, int c, int R) {
  system("clear");
  cout << mangenta
       << "====================================================="
          "====\n";
  cout << "\t\t      ROUND " << R << endl;
  cout << "====================================================="
          "====\n\n"
       << reset;
  cout << cyan << "Player :" << p << " || " << "Computer :" << c
       << "\n_________________________________________________________" << reset
       << endl
       << endl;
}
int computer(int pl, int mode, int level) {
  int guess = 0;

  uniform_int_distribution<int> dist(0, 9);
  int cpu = dist(gen);

  if (mode == 1) {
    guess = cpu;
  } else if (mode == 2) {
    uniform_int_distribution<int> dist(1, 100);
    int percentage = dist(gen);

    switch (level) {
    case 1: {
      guess = cpu;
      break;
    }
    case 2: {
      if (percentage > 50) {
        guess = pl;
      } else {
        guess = cpu;
      }
      break;
    }
    case 3: {
      if (percentage > 20) {
        guess = pl;
      } else {
        guess = cpu;
      }
      break;
    }
    default:
      guess = cpu;
      break;
    }
  }
  return guess;
}
int player_value(int min, int max) {
  int value;
  do {
    cout << yellow << ">> " << reset;
    cin >> value;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(10000, '\n');
    } else if (value < min || value > max) {
      cin.ignore(10000, '\n');
    } else {
      cin.ignore(10000, '\n');
    }
  } while (cin.fail() || value < min || value > max);

  return value;
}
