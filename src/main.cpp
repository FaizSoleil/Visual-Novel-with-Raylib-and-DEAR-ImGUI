#include <vector>
#include <iostream>
#include "../include/user_defined_data.hpp"
#include "../include/TreeNode.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"
#include "../include/Gameloop.hpp"

int main() {
std::vector<Gameloop::PlayerSave> save_file;

        // --- Scenes ---
        dsa::TreeNode theWings;
        theWings.setScene({ "ending_a", "The Wings", "assets/img/test_3.png" });
        theWings.enqueueDialogue({ "", "ending_a", "Have you ever seen a stuffed genius?",              1 });
        theWings.enqueueDialogue({ "", "ending_a", "I am happy. At a time like this, even love is pleasant.", 2 });

        dsa::TreeNode metamorphosis;
        metamorphosis.setScene({ "ending_b", "Metamorphosis", "assets/img/test_3.png" });
        metamorphosis.enqueueDialogue({ "", "ending_b", "As GREGOR SAMSA awoke one morning from uneasy dreams he found himself transformed in his bed into a gigantic insect.", 1 });
        metamorphosis.enqueueDialogue({ "", "ending_b", "He was lying on his hard, as it were armor-plated, back.", 2 });

        dsa::TreeNode scene2;
        scene2.setScene({ "scene_2", "Scene 2", "assets/img/test_2.png" });
        scene2.enqueueDialogue({ "", "scene_2", "I caught the two o'clock bus. It was very hot.",      1 });
        scene2.enqueueDialogue({ "", "scene_2", "I ate at the restaurant, at Celeste's, as usual.",    2 });
        scene2.enqueueDialogue({ "", "scene_2", "Everybody felt very sorry for me.",                   3 });
        scene2.enqueueDialogue({ "", "scene_2", "Celeste said, \"You only have one mother.\"",         4 });
        scene2.enqueueDialogue({ "", "scene_2", "Hwell...",                                            5 });
        scene2.addChoice(dsa::Choice({ "", "scene_2", "ending_a", "The Wings"      }));
        scene2.addChoice(dsa::Choice({ "", "scene_2", "ending_b", "Metamorphosis"  }));

        dsa::TreeNode scene1;
        scene1.setScene({ "sc000", "Scene 1", "assets/img/test_1.png" });
        scene1.enqueueDialogue({ "", "sc000", "Maman died today. Or yesterday maybe, I don't know.",                              1 });
        scene1.enqueueDialogue({ "", "sc000", "I got a telegram from the home: \"Mother deceased. Funeral tomorrow. Faithfully yours.\"", 2 });
        scene1.enqueueDialogue({ "", "sc000", "That doesn't mean anything. Maybe it was yesterday.",                              3 });
        scene1.enqueueDialogue({ "", "sc000", "The old people's home is at Marengo, about eighty kilometers from Algiers.",       4 });
        scene1.enqueueDialogue({ "", "sc000", "I'll take the two o'clock bus and get there in the afternoon.",                    5 });
        scene1.addChoice(dsa::Choice({ "", "sc000", "scene_2", "..." }));

        std::vector<dsa::TreeNode*> lookup_table = { &scene1, &scene2, &theWings, &metamorphosis };
        // for (auto& node_ptr : lookup_table)
        // {
        //         node_ptr->connectChoiceNextScenePtr(lookup_table);
        // }

        dsa::Tree scene_tree(lookup_table);
        save_file = Gameloop::renderVisualNovel(&scene_tree, save_file);

        return 0;
}