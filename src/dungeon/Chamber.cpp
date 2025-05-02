// #include "../../include/dungeon/Chamber.hpp"
// #include "../../include/utils/Rng.hpp"


// Chamber::Chamber(Unit *player, string &dungeonClass, bool isBoss)
//     : player(player), dungeonClass(dungeonClass), isBoss(isBoss) {
//     int numEnemies = randomIntInRange(1, 3);
//     int enemyType,level;
    
//     if (dungeonClass == "S") {
//         for(int i = 0; i < numEnemies; i++) {
//             enemyType = randomIntInRange(1, 4);
//             level = randomIntInRange(50, 100);
//             if (enemyType == 1) {
//                 enemies.push_back(new Goblin(level));
//             }
//             else if (enemyType == 2) {
//                 enemies.push_back(new Slime(level));
//             } else if (enemyType == 3) {
//                 enemies.push_back(new Skeleton(level));
//             } else if (enemyType == 4) {
//                 enemies.push_back(new Orc(level));
//             }
//         }
//         level = randomIntInRange(50, 100);
//     } else if (dungeonClass == "A") {
//         for (int i = 0; i < numEnemies; i++)
//         {
//             enemyType = randomIntInRange(1, 4);
//             level = randomIntInRange(30, 70);
//             if (enemyType == 1)
//             {
//                 enemies.push_back(new Goblin(level));
//             }
//             else if (enemyType == 2)
//             {
//                 enemies.push_back(new Slime(level));
//             }
//             else if (enemyType == 3)
//             {
//                 enemies.push_back(new Skeleton(level));
//             }
//             else if (enemyType == 4)
//             {
//                 enemies.push_back(new Orc(level));
//             }
//         }
//         level = randomIntInRange(30, 70);
//     } else if (dungeonClass == "B") {
//         for (int i = 0; i < numEnemies; i++)
//         {
//             enemyType = randomIntInRange(1, 4);
//             level = randomIntInRange(20, 50);
//             if (enemyType == 1)
//             {
//                 enemies.push_back(new Goblin(level));
//             }
//             else if (enemyType == 2)
//             {
//                 enemies.push_back(new Slime(level));
//             }
//             else if (enemyType == 3)
//             {
//                 enemies.push_back(new Skeleton(level));
//             }
//             else if (enemyType == 4)
//             {
//                 enemies.push_back(new Orc(level));
//             }
//         }
//         level = randomIntInRange(20, 50);
//     }
//     else if (dungeonClass == "C") {
//         for (int i = 0; i < numEnemies; i++)
//         {
//             enemyType = randomIntInRange(1, 4);
//             level = randomIntInRange(10, 35);
//             if (enemyType == 1)
//             {
//                 enemies.push_back(new Goblin(level));
//             }
//             else if (enemyType == 2)
//             {
//                 enemies.push_back(new Slime(level));
//             }
//             else if (enemyType == 3)
//             {
//                 enemies.push_back(new Skeleton(level));
//             }
//             else if (enemyType == 4)
//             {
//                 enemies.push_back(new Orc(level));
//             }
//         }
//         level = randomIntInRange(10, 35);
//     } else if (dungeonClass == "D") {
//         for (int i = 0; i < numEnemies; i++)
//         {
//             enemyType = randomIntInRange(1, 4);
//             level = randomIntInRange(0, 25);
//             if (enemyType == 1)
//             {
//                 enemies.push_back(new Goblin(level));
//             }
//             else if (enemyType == 2)
//             {
//                 enemies.push_back(new Slime(level));
//             }
//             else if (enemyType == 3)
//             {
//                 enemies.push_back(new Skeleton(level));
//             }
//             else if (enemyType == 4)
//             {
//                 enemies.push_back(new Orc(level));
//             }
//         }
//     level = randomIntInRange(0, 25);
//     } else if (dungeonClass == "E") {
//     for (int i = 0; i < numEnemies; i++)
//     {
//         enemyType = randomIntInRange(1, 4);
//         level = randomIntInRange(0, 10);
//         if (enemyType == 1)
//         {
//             enemies.push_back(new Goblin(level));
//         }
//         else if (enemyType == 2)
//         {
//             enemies.push_back(new Slime(level));
//         }
//         else if (enemyType == 3)
//         {
//             enemies.push_back(new Skeleton(level));
//         }
//         else if (enemyType == 4)
//         {
//             enemies.push_back(new Orc(level));
//         }
//     }
//     level = randomIntInRange(0, 10);
//     }
//     else //special class
//     {
//         for (int i = 0; i < numEnemies; i++)
//         {
//             enemyType = randomIntInRange(1, 4);
//             level = randomIntInRange(0, 150);
//             if (enemyType == 1)
//             {
//                 enemies.push_back(new Goblin(level));
//             }
//             else if (enemyType == 2)
//             {
//                 enemies.push_back(new Slime(level));
//             }
//             else if (enemyType == 3)
//             {
//                 enemies.push_back(new Skeleton(level));
//             }
//             else if (enemyType == 4)
//             {
//                 enemies.push_back(new Orc(level));
//             }
//         }
//         level = randomIntInRange(0, 150);
//     }
//     if (isBoss)
//     {
//         int boss = randomIntInRange(1, 4);
//         if (boss == 1)
//         {
//             enemies.push_back(new Ogre(level));
//         }
//         else if (boss == 2)
//         {
//             enemies.push_back(new DemonLord(level));
//         }
//         else if( boss == 3)
//         {
//             enemies.push_back(new DarkKnight(level));
//         }
//         else if (boss == 4)
//         {
//             enemies.push_back(new Lich(level));
//         }
//     }

// }


// bool Chamber::enemyLives() {
//     bool anyAlive = false;
//     for (auto enemy : enemies) {
//         if (enemy->getHealth() > 0) {
//             anyAlive = anyAlive && true;
//         }
//         else{
//             anyAlive = anyAlive && false;
//         }
//     }
//     return anyAlive;
// }

// bool Chamber::playerLives() {
//     return player->getHealth() > 0;
// }

// void Chamber::startChamber() {
//     cout << "You have entered a chamber of class " << dungeonClass << endl;
//     cout << "You have encountered " << enemies.size() << " enemies!" << endl;
//     for (auto enemy : enemies) {
//         enemy->displayMob();
//     }
//     while (enemyLives() && playerLives()) {
        
//     }
// }