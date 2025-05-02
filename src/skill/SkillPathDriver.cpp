// #include "../include/skill/SkillPath.hpp"
// #include <iostream>
// #include <string>

// int main()
// {
//     // Create a skill
//     Skill fireball("Fireball", 10, 5, 50, 0.8, nullptr);
//     Skill fireball2("Fireball2", 10, 5, 50, 0.8, nullptr);
//     Skill fireball3("Fireball3", 10, 5, 50, 0.8, nullptr);
//     Skill fireball21("Fireball21", 10, 5, 50, 0.8, nullptr);
//     Skill fireball22("Fireball22", 10, 5, 50, 0.8, nullptr);
//     Skill fireball23("Fireball23", 10, 5, 50, 0.8, nullptr);

//     // Create a skill path node
//     SkillPathNode *root = new SkillPathNode(fireball);
//     SkillPathNode *child1 = new SkillPathNode(fireball2);
//     SkillPathNode *child2 = new SkillPathNode(fireball3);
//     SkillPathNode *child3 = new SkillPathNode(fireball21);
//     SkillPathNode *child4 = new SkillPathNode(fireball22);
//     SkillPathNode *child5 = new SkillPathNode(fireball23);

//     root->addChild(child1);
//     root->addChild(child2);
//     child1->addChild(child3);
//     child1->addChild(child4);
//     child3->addChild(child5);
//     child4->addChild(child5);

//     // Create a skill path
//     SkillPath skillPath(root);
//     // Display the skill path
//     vector<Skill *> skills;
//     skills.push_back(&fireball);
//     while (true)
//     {
//         int choice;
//         std::cout << "1. Display Skill Path\n2. Learn Skill\n3. display list\n4. Exit\nEnter your choice: ";
//         std::cin >> choice;
//         if (choice == 1)
//         {
//             skillPath.displaySkillPath();
//         }
//         else if (choice == 2)
//         {
//             skillPath.learnSkill(skills);
//         }
//         else if (choice == 3)
//         {
//             std::cout << "Learned Skills:" << std::endl;
//             for (const auto &skill : skills)
//             {
//                 skill->displaySkill();
//             }
//         }
//         else
//         {
//             std::cout << "Invalid choice. Please try again." << std::endl;
//             break;
//         }
//     }

//     return 0;
// }