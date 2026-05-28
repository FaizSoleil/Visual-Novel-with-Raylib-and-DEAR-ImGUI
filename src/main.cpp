#include <vector>
#include "../include/Gameloop.hpp"

int main()
{
    std::vector<Gameloop::PlayerSave> save_file;

    Gameloop::Scene TheWings;
    TheWings.id_scene        = "ending_a";
    TheWings.background_image = "assets/img/test_3.png";
    TheWings.line_scene      = {
        "Have you ever seen a stuffed genius?",
        "I am happy. At a time like this, even love is pleasant."
    };

    Gameloop::Scene Metamorphosis;
    Metamorphosis.id_scene         = "ending_b";
    Metamorphosis.background_image = "assets/img/test_3.png";
    Metamorphosis.line_scene       = {
        "As GREGOR SAMSA awoke one morning from uneasy dream he found himself transformed in his bed into a gigantic insect.",
        "He was lying on his hard, as it were armor-plated, back."
    };

    Gameloop::Scene scene2;
    scene2.id_scene         = "scene_2";
    scene2.background_image = "assets/img/test_2.png";
    scene2.line_scene       = {
        "I caught the two o'clock bus. It was very hot.",
        "I ate at the restaurant, at Celeste's, as usual.",
        "Everybody felt very sorry for me.",
        "Celeste said, \"You only have one mother.\"",
        "Hwell..."
    };
    scene2.choices = {
        { "The Wings",  &TheWings },
        { "Metamorphosis", &Metamorphosis }
    };


    Gameloop::Scene scene1;
    scene1.id_scene         = "scene_1";
    scene1.background_image = "assets/img/test_1.png";
    scene1.line_scene       = {
        "Maman died today. Or yesterday maybe, I don't know.",
        "I got a telegram from the home: \"Mother deceased. Funeral tomorrow. Faithfully yours.\"",
        "That doesn't mean anything. Maybe it was yesterday.",
        "The old people's home is at Marengo, about eighty kilometers from Algiers.",
        "I'll take the two o'clock bus and get there in the afternoon.",
    };
    scene1.choices = { { "...", &scene2 } };

    save_file = Gameloop::renderVisualNovel(&scene1, save_file);

    return 0;
}