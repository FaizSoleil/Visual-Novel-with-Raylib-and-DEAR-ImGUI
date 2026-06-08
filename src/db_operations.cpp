#include <iostream>
#include "sqlite3.h"
#include "../include/db_operations.hpp"



// get all scenes from database and return it in the form
// of vector of Scene, which is a struct ver. of database

using global::TableScene;
using global::TableLine;
using global::TableChoice;
using global::TablePlayerSave;

namespace database {

static int openDatabase(const char* directory, sqlite3** DB);
static int insertData(const char* directory, std::string table, std::string values);
static std::vector<std::vector<std::string>> db_select(const char* directory, std::string table, std::string columns, std::string where_clause = "");

std::vector<TableScene> getScenes(const char* dir, std::string where) 
{
    auto rows = db_select(dir, "Scene", "*");
    std::vector<TableScene> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[2]});
    return out;
}

// same thing as getScenes but for Lines
std::vector<TableLine> getLines(const char* dir, std::string where )
{
    auto rows = db_select(dir, "Line", "*");
    std::vector<TableLine> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[3], std::stoi(r[2])}); // immediately convert string to int for line_order column
    return out;
}

// same thing as getChoice but for Choices
std::vector<TableChoice> getChoices(const char* dir, std::string where)
{
    auto rows = db_select(dir, "Choice", "*");
    std::vector<TableChoice> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[2], r[3]});
    return out;
}

std::vector<TablePlayerSave> getPlayerSave(const char* dir, std::string where)
{
    auto rows = db_select(dir, "PlayerSave", "*");
    std::vector<TablePlayerSave> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[2]});
    return out;
}

int savePlayerData(const char* dir, const std::vector<TablePlayerSave>& saves)
{
    sqlite3* DB;
    sqlite3_stmt* stmt = nullptr;

    if (openDatabase(dir, &DB) != SQLITE_OK)
        return -1;

    std::string query = "INSERT OR REPLACE INTO PlayerSave (id_save, name, id_scene) VALUES (?, ?, ?);";

    for (const auto& save : saves)
    {
        if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        {
            std::cerr << "Error prepare savePlayerData: " << sqlite3_errmsg(DB) << "\n";
            sqlite3_close(DB);
            return -1;
        }

        sqlite3_bind_text(stmt, 1, save.id.c_str(),           -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, save.player_name.c_str(),  -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, save.id_scene.c_str(),     -1, SQLITE_TRANSIENT);

        int status = sqlite3_step(stmt);
        if (status != SQLITE_DONE)
            std::cerr << "Error insert savePlayerData: " << sqlite3_errmsg(DB) << "\n";

        sqlite3_finalize(stmt);
        stmt = nullptr;
    }

    sqlite3_close(DB);
    return 0;
}

// Update a single save slot by id. Uses INSERT OR REPLACE so it also works
// as an upsert — if the row doesn't exist yet it creates it.
int updatePlayerSave(const char* dir, const global::TablePlayerSave& save)
{
    sqlite3* DB;
    sqlite3_stmt* stmt = nullptr;

    if (openDatabase(dir, &DB) != SQLITE_OK)
        return -1;

    std::string query = "INSERT OR REPLACE INTO PlayerSave (id_save, name, id_scene) VALUES (?, ?, ?);";

    if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Error prepare updatePlayerSave: " << sqlite3_errmsg(DB) << "\n";
        sqlite3_close(DB);
        return -1;
    }

    sqlite3_bind_text(stmt, 1, save.id.c_str(),           -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, save.player_name.c_str(),  -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, save.id_scene.c_str(),     -1, SQLITE_TRANSIENT);

    int status = sqlite3_step(stmt);
    if (status != SQLITE_DONE)
        std::cerr << "Error step updatePlayerSave: " << sqlite3_errmsg(DB) << "\n";

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    return (status == SQLITE_DONE) ? 0 : -1;
}

// Return amount of rows in a table. where_clause parameter can be left empty to select all rows. 
// where_clause should follow SQL format eg. SELECT * FROM table WHERE [[id < 3]] <-- this is where_clause
int db_count(const char* directory, std::string table, std::string where_clause /* = "" */)
{
    sqlite3* DB;
    char* messageError = nullptr;
    int count = -1; 

    std::string query = "SELECT COUNT(*) FROM " + table;
    if (!where_clause.empty())
        query += " WHERE " + where_clause;
    query += ";";

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    // Lambda syntax is defined by sqlite, we just follow their whims
    // void* data is a pointer to our count variable, 
    // while char** values is the result that we get from query executed by sqlite3_exec
    auto callback = [](void* data, int, char** values, char**) -> int {
        if (values[0])
            *static_cast<int*>(data) = std::stoi(values[0]);
        return 0;
    };

    int status = sqlite3_exec(DB, query.c_str(), callback, &count, &messageError);
    if (status != SQLITE_OK)
    {
        std::cerr << "Error count: " << (messageError ? messageError : "unknown") << "\n";
        sqlite3_free(messageError);
    }

    sqlite3_close(DB);
    return count;
}

// Open a connection to a database, if it doesn't exist, create it. Activates foreign key for the database.
// Call this everywhere that affects DB. 
static int openDatabase(const char* directory, sqlite3** DB)   
{
    int status = sqlite3_open(directory, DB);

    if (status != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(*DB) << "\n";
        return status;
    }

    char* error_message = nullptr;
    sqlite3_exec(*DB, "PRAGMA foreign_keys = ON;", NULL, 0, &error_message);
    sqlite3_free(error_message);

    return SQLITE_OK;
}

// it seems that the alternative method, binding that is, would be preferred.
// since we let our players insert a player name, a weirdly formatted name might break queries
// but that's tomorrow's problem, I wanna sleep
// i think it's still worth knowing, the sqlite3_exec method

// create table
// ideally only need to be called once for .db initialization
static int createTable(const char* directory, std::string query)
{
    sqlite3* DB;
    char* messageError = nullptr;
    
    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    int status = sqlite3_exec(DB, query.c_str(), NULL, 0, &messageError);
    if (status != SQLITE_OK)
    {
        std::cerr << "Error insert!\n";
        sqlite3_free(messageError);
    }
    else
        std::cout << "Inserted row successfully!\n";

    sqlite3_close(DB);
    return 0;
}

// SELECT * FROM Table, return rows in form of
// vector of vectors of strings
static std::vector<std::vector<std::string>> db_select(
    const char* directory,
    std::string table,
    std::string columns,
    std::string where_clause
    )
{
    sqlite3* DB;
    sqlite3_stmt* stmt = nullptr;
    std::vector<std::vector<std::string>> results;

    std::string query = "SELECT " + columns + " FROM " + table;
    if (!where_clause.empty())
        query += " WHERE " + where_clause;
    query += ";";

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return results;

    if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Error prepare select: " << sqlite3_errmsg(DB) << "\n";
        sqlite3_close(DB);
        return results;
    }

    int col_count = sqlite3_column_count(stmt);

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        std::vector<std::string> row;
        for (int i = 0; i < col_count; i++)
        {
            // sqlite3_column_text returns NULL for SQL NULL values
            const unsigned char* val = sqlite3_column_text(stmt, i);
            row.push_back(val ? reinterpret_cast<const char*>(val) : "");
        }
        results.push_back(row);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    return results;
}

// for inserting data into specified table
// format of 'values' param is eg. "('id001', 'scene_forest', 3)"
static int insertData(const char* directory, std::string table, std::string values)
{
    sqlite3* DB;
    sqlite3_stmt* stmt = nullptr;

    std::string query = "INSERT INTO " + table + " VALUES " + values + ";";

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Error prepare: " << sqlite3_errmsg(DB) << "\n";
        sqlite3_close(DB);
        return -1;
    }

    int status = sqlite3_step(stmt);
    if (status != SQLITE_DONE)
        std::cerr << "Error insert: " << sqlite3_errmsg(DB) << "\n";
    else
        std::cout << "Inserted into " << table << " successfully!\n";

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    
    return status == SQLITE_DONE ? 0 : -1;
}

// Delete all rows in a table
// SQLite3 has no truncate query, so this is the equivalent
static int db_truncate(const char* directory, std::string table)
{
    sqlite3* DB;
    char* messageError = nullptr;

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    std::string query = "DELETE FROM " + table + ";";
    int status = sqlite3_exec(DB, query.c_str(), NULL, 0, &messageError);
    if (status != SQLITE_OK)
    {
        std::cerr << "Error truncate: " << (messageError ? messageError : "unknown") << "\n";
        sqlite3_free(messageError);
        sqlite3_close(DB);
        return -1;
    }

    std::string reset = "DELETE FROM sqlite_sequence WHERE name='" + table + "';";
    sqlite3_exec(DB, reset.c_str(), NULL, 0, nullptr);

    std::cout << "Table " << table << " truncated.\n";
    sqlite3_close(DB);
    return 0;
}

// ------------------- don't mind these --------------------

// used one time to initialize test tables
int insertData_VN(const char* directory)
{
    std::string insert_scene_test, insert_line_test, insert_choice_test;
    
    // truncate all tables for every insert, so there's no need to delete .db file every time
    db_truncate(directory, "Scene");
    db_truncate(directory, "Line");
    db_truncate(directory, "Choice");

// --- SCENE TABLE ---
std::string insert_scene = 
                   "('sc000', 'alfax-park', 'assets/img/alfax_park.jpg'),"
                   "('sc001', 'puri-crossroad', 'assets/img/puri_crossroad.jpg'),"
                   "('sc002', 'thouse-entrance', 'assets/img/thouse_entrance.jpg'),"
                   "('sc003', 'puri-cat', 'assets/img/puri_cat.jpg'),"
                   "('sc004', 'thouse-person-1', 'assets/img/thouse_person_1.jpg'),"
                   "('sc005', 'thouse-hallway', 'assets/img/thouse_hallway.jpg'),"
                   "('sc006', 'thouse-empty-room', 'assets/img/thouse_empty_room.jpg'),"
                   "('sc007', 'thouse-stairway-1', 'assets/img/thouse_stairway_1.jpg'),"
                   "('sc008', 'puri-cat(1)', 'assets/img/puri_cat.jpg'),"
                   "('sc009', 'thouse-stairway-2', 'assets/img/thouse_stairway_2.jpg'),"
                   "('sc010', 'thouse-person-2', 'assets/img/thouse_person_2.jpg'),"
                   "('sc011', 'thouse-upstairs', 'assets/img/thouse_upstairs.jpg'),"
                   "('sc012', 'thouse-downstairs-bright', 'assets/img/thouse_downstairs_bright.jpg'),"
                   "('sc013', 'kontrak-frontyard', 'assets/img/kontrak_frontyard.jpg'),"
                   "('sc014', 'puri-bright', 'assets/img/puri_bright.jpg'),"
                   "('sc015', 'agam-table', 'assets/img/agam_table.jpg'),"
                   "('sc016', 'agam-stair', 'assets/img/agam_stair.jpg'),"
                   "('sc017', 'kontrak-toilet', 'assets/img/kontrak_toilet.jpg'),"
                   "('sc018', 'thouse-downstairs-bright(1)', 'assets/img/thouse_downstairs_bright.jpg'),"
                   "('sc019', 'puri-chicken', 'assets/img/puri_chicken.jpg'),"
                   "('sc020', 'kontrak-window', 'assets/img/kontrak_window.jpg'),"
                   "('sc021', 'ppbs-sky', 'assets/img/ppbs_sky.jpg'),"
                   "('sc022', 'thouse-outtrance', 'assets/img/thouse_outtrance.jpg'),"
                   "('sc023', 'puri-cat(2)', 'assets/img/puri_cat.jpg'),"
                   "('sc024', 'puri-cat(3)', 'assets/img/puri_cat.jpg'),"
                   "('sc025', 'puri-cat(4)', 'assets/img/puri_cat.jpg'),"
                   "('sc026', 'dark-sky(1)', 'assets/img/dark_sky.jpg')";

// --- LINE TABLE ---
std::string insert_line = 
    "('ln001', 'sc000', 1, '3rd of June, 2026.'),"
    "('ln002', 'sc000', 2, 'The day where I will be judged for my actions, my life given values by its pages.'),"
    "('ln003', 'sc000', 3, 'But I desired no such thing, why should I?'),"
    "('ln004', 'sc000', 4, 'And so I pedaled my bike to god knows where (around my neighbourhood).'),"
    "('ln005', 'sc000', 5, 'And I pedaled and pedaled.'),"
    "('ln006', 'sc000', 6, 'The hour hand of my wristwatch passed by eight weightlessly, yet I''m miles away from where I''m supposed to be.'),"
    "('ln007', 'sc001', 1, 'The familiar road twisted and turned familiarly.'),"
    "('ln008', 'sc001', 2, 'Until I was presented with a sight I couldn''t ignore.'),"
    "('ln009', 'sc001', 3, 'A white building stood where empty land was. Since when has this been here?'),"
    "('ln010', 'sc002', 1, '...'),"
    "('ln011', 'sc002', 2, 'I wasn''t someone that would be so easily pulled in by curiosity.'),"
    "('ln012', 'sc002', 3, 'So why did I even considered taking a step inside?'),"
    "('ln013', 'sc002', 4, 'Maybe it was the exhilaration of escaping judgement.'),"
    "('ln014', 'sc002', 5, '.....'),"
    "('ln015', 'sc002', 6, 'There were no signs of life, aside from the dozens of shoes sitting on racks.'),"
    "('ln016', 'sc002', 7, 'As if this building that came out of nowhere was filled with life.'),"
    "('ln017', 'sc003', 1, '\"''Twas a wise choice,\" meowed a cat.'),"
    "('ln018', 'sc003', 2, '\"Huh?\"'),"
    "('ln019', 'sc003', 3, '\"Had thou taken but a step into that accursed abode,'),"
    "('ln020', 'sc003', 4, '\"thy existence, ''twould be entangled across time.\"'),"
    "('ln021', 'sc003', 5, 'Putting the absurdity of the situation aside, I asked to the cat, \"What does that even mean?\"'),"
    "('ln022', 'sc003', 6, '\"Art thou truly that curious?\"'),"
    "('ln023', 'sc004', 1, '...the door locked itself behind me the moment I entered.'),"
    "('ln024', 'sc004', 2, 'And it won''t budge...'),"
    "('ln025', 'sc004', 3, 'Welp, what can I do?'),"
    "('ln026', 'sc004', 4, 'The hallway was lit brightly, and there''s still no signs of life.'),"
    "('ln027', 'sc004', 5, 'The narrow room I stood in was way too pristine, not even a hint of lint on the floor.'),"
    "('ln028', 'sc004', 6, 'If there were no person here, then what of the shoes on the front?'),"
    "('ln029', 'sc004', 7, 'The two door on my side was locked.'),"
    "('ln030', 'sc005', 1, 'Two doors and a stair going up.'),"
    "('ln031', 'sc005', 2, 'One of the door was locked, and there''s no way I could break down a steel door.'),"
    "('ln032', 'sc005', 3, 'So there were only two choices for me.'),"
    "('ln033', 'sc006', 1, 'I opened the door to an almost empty room.'),"
    "('ln034', 'sc006', 2, 'Even more soundless and pristine than the hallway.'),"
    "('ln035', 'sc006', 3, 'I would have thought I had stepped into nothingness, if not for the few furnitures inside.'),"
    "('ln036', 'sc006', 4, 'The objects on the coffee table filled me with more questions.'),"
    "('ln037', 'sc006', 5, 'It was as if this place was trying to seem like it was lived in.'),"
    "('ln038', 'sc006', 6, 'Attempting to replicate life.'),"
    "('ln039', 'sc006', 7, 'But all it could is do imitate traces of the living.'),"
    "('ln040', 'sc006', 8, '\"That''s that then,\" I thought as I turned to leave the room.'),"
    "('ln041', 'sc007', 1, 'Higher floors are usually more fun anyway, right?'),"
    "('ln042', 'sc007', 2, 'The staircase was brightly lit as the hallways were.'),"
    "('ln043', 'sc008', 1, '\"''Twas a wise choice,\" meowed a cat.'),"
    "('ln044', 'sc008', 2, '\"Huh?\"'),"
    "('ln045', 'sc008', 3, '\"Had thou taken but a step into that accursed abode,'),"
    "('ln046', 'sc008', 4, '\"thy existence, ''twould be entangled across time.\"'),"
    "('ln047', 'sc008', 5, 'Putting the absurdity of the situation aside, I asked the feline, \"What does that even mean?\"'),"
    "('ln048', 'sc008', 6, '\"''Tis not a difficult thing to understand is it?\" it purred back.'),"
    "('ln049', 'sc008', 7, '\"Huh?\"'),"
    "('ln050', 'sc008', 8, 'END'),"
    "('ln051', 'sc009', 1, '.....'),"
    "('ln052', 'sc009', 2, '..........'),"
    "('ln053', 'sc009', 3, '.....................'),"
    "('ln054', 'sc009', 4, 'How many flights of stairs had I walked past by then?'),"
    "('ln055', 'sc009', 5, 'I stopped counting after ten. What kind of madman built this place?'),"
    "('ln056', 'sc009', 6, 'A glance at my wristwatch showed that not even a minute had passed since I walked into the building.'),"
    "('ln057', 'sc009', 7, 'Maybe I counted wrong?'),"
    "('ln058', 'sc009', 8, '\"What do I even do here...?\"'),"
    "('ln059', 'sc010', 1, 'The moment I turned back, that hallway was right below me.'),"
    "('ln060', 'sc010', 2, 'Are you kidding me?'),"
    "('ln061', 'sc011', 1, 'And I kept going.'),"
    "('ln062', 'sc011', 2, 'And I kept going.'),"
    "('ln063', 'sc011', 3, 'And I kept going.'),"
    "('ln064', 'sc011', 4, '...'),"
    "('ln065', 'sc011', 5, 'And I kept going.'),"
    "('ln066', 'sc011', 6, 'Past the bright white walls that blinds me.'),"
    "('ln067', 'sc011', 7, 'Past the endless wood railings that prevented me from falling.'),"
    "('ln068', 'sc011', 8, 'Up the smooth concrete steps.'),"
    "('ln069', 'sc011', 9, 'And on, and on, and on.'),"
    "('ln070', 'sc011', 10, 'For what felt like eternity.'),"
    "('ln071', 'sc012', 1, 'As I was about to get down, I heard a click from the front door.'),"
    "('ln072', 'sc013', 1, 'What greeted my eyes wasn''t the same strange entrance.'),"
    "('ln073', 'sc013', 2, 'But my own small frontyard.'),"
    "('ln074', 'sc013', 3, 'I looked back and saw my home.'),"
    "('ln075', 'sc013', 4, 'My bike rested where it was earlier in the morning.'),"
    "('ln076', 'sc013', 5, 'And... the sun stood where it was earlier in the morning.'),"
    "('ln077', 'sc014', 1, 'The wristwatch''s hour hand pointed to seven.'),"
    "('ln078', 'sc014', 2, 'An hour before my impending judgment.'),"
    "('ln079', 'sc014', 3, 'Was this a sign by the universe, telling me I should follow through with my responsibilities?'),"
    "('ln080', 'sc014', 4, '\"........\"'),"
    "('ln081', 'sc014', 5, '\"Nah, I''m not going.\"'),"
    "('ln082', 'sc014', 6, 'END'),"
    "('ln083', 'sc015', 1, '??'),"
    "('ln084', 'sc015', 2, 'Instead of the white and gray hallway I expected...'),"
    "('ln085', 'sc015', 3, '\"What is this supposed to be...\"'),"
    "('ln086', 'sc015', 4, 'Wooden tables and benches, enough for a dozen person.'),"
    "('ln087', 'sc015', 5, 'On each brightly painted wall was a unit of fan.'),"
    "('ln088', 'sc015', 6, 'A cafe?'),"
    "('ln089', 'sc016', 1, 'I was greeted by another part of the room.'),"
    "('ln090', 'sc016', 2, '......'),"
    "('ln091', 'sc016', 3, 'It seemed like the building heard about my main complaints.'),"
    "('ln092', 'sc016', 4, 'Indeed, this place now looked like a fully fledged cafe!'),"
    "('ln093', 'sc016', 5, 'Aside from the lack of humans, of course.'),"
    "('ln094', 'sc016', 6, 'I''m fine with that. Don''t do anything about that, please.'),"
    "('ln095', 'sc017', 1, 'The toilet didn''t look as pristine as the hallway at entrance.'),"
    "('ln096', 'sc017', 2, 'Nor did it fits the cafe I was just in.'),"
    "('ln097', 'sc017', 3, 'The water was on, that''s nice.'),"
    "('ln098', 'sc018', 1, 'It seemed that the cafe was what''s on the upstairs.'),"
    "('ln099', 'sc018', 2, 'Though it surely didn''t look like it when I peeked from below....'),"
    "('ln100', 'sc018', 3, 'Then I heard a click from the direction of the front door.'),"
    "('ln101', 'sc019', 1, '.....'),"
    "('ln102', 'sc019', 2, 'What..?'),"
    "('ln103', 'sc019', 3, 'Where.. how did I even got here?'),"
    "('ln104', 'sc019', 4, 'The order of events didn''t make sense.'),"
    "('ln105', 'sc019', 5, 'There wasn''t even a scene of the the entrance! You can''t just drop me here out of nowhere!'),"
    "('ln106', 'sc019', 6, 'Am I even in my neighborhood? Whose chicken is this?'),"
    "('ln107', 'sc019', 7, 'END'),"
    "('ln108', 'sc020', 1, 'And once more, I was transported to an entirely different room.'),"
    "('ln109', 'sc020', 2, 'Even if the story is short, that doesn''t mean you can just do the same thing over and over...'),"
    "('ln110', 'sc020', 3, 'But this one room was truly different from all previous rooms.'),"
    "('ln111', 'sc020', 4, 'Because there was a window.'),"
    "('ln112', 'sc020', 5, 'And from it was sunlight that carried with it warmth.'),"
    "('ln113', 'sc020', 6, 'During the entirety of this short voyage of mine, I was bathed only in fluorescent lights.'),"
    "('ln114', 'sc021', 1, 'The blowing wind grazed my skin.'),"
    "('ln115', 'sc021', 2, 'Where this tale of mine is going, huh?'),"
    "('ln116', 'sc021', 3, 'I wonder too.'),"
    "('ln117', 'sc021', 4, 'END'),"
    "('ln118', 'sc022', 1, 'With quiet relief, I walked towards the black metal door.'),"
    "('ln119', 'sc022', 2, '\"That was quite the journey,\" I thought.'),"
    "('ln120', 'sc023', 1, '.......'),"
    "('ln121', 'sc023', 2, '\"Greetings,\" purred the cat.'),"
    "('ln122', 'sc023', 3, 'This isn''t right, there must be some kind of continuation error...'),"
    "('ln123', 'sc023', 4, 'How did I went from a room to the outdoors all of a sudden?'),"
    "('ln124', 'sc023', 5, '\"Indeed, such things must be confusing for thee. I assure thee, it surely is not due to the writer not knowing whereth to bring this tale of yours.\"'),"
    "('ln125', 'sc023', 6, '\"Is that so...\"'),"
    "('ln126', 'sc024', 1, '\"Then simply take a step back.\"'),"
    "('ln127', 'sc024', 2, '\"Huh?\"'),"
    "('ln128', 'sc024', 3, '\"Or thou can starteth over. Or thou can be wise and take a step forward, and forget all about this short tale of thee.\"'),"
    "('ln129', 'sc024', 4, '\"Thy fate is in thy own hands.\"'),"
    "('ln130', 'sc024', 5, 'END'),"
    "('ln131', 'sc025', 1, '\"...\"'),"
    "('ln132', 'sc025', 2, '\"Is that so?\" it meowed.'),"
    "('ln133', 'sc025', 3, '\"Uh...\"'),"
    "('ln134', 'sc025', 4, '\"That''s alright,\" it purred.'),"
    "('ln135', 'sc025', 5, 'END'),"
    "('ln136', 'sc026', 1, 'I woke up under a sky adorned in dark grey clouds.'),"
    "('ln137', 'sc026', 2, 'Chirps and caws of birds gliding above the trees, I assumed to escape the coming storm.'),"
    "('ln138', 'sc026', 3, 'I... was laying on a familiar empty plot.'),"
    "('ln139', 'sc026', 4, 'My mountain bike laid on the ground near me.'),"
    "('ln140', 'sc026', 5, 'The hour hand of my wristwatch pointed at nine.'),"
    "('ln141', 'sc026', 6, '...what was I doing?'),"
    "('ln142', 'sc026', 7, 'It felt like I just went through hell, even though I had successfully ditched my judgment.'),"
    "('ln143', 'sc026', 8, '.....'),"
    "('ln144', 'sc026', 9, 'Raindrops fell onto me.'),"
    "('ln145', 'sc026', 10, 'END')";

// --- CHOICE TABLE ---
std::string insert_choice = 
    "('chc001', 'sc000', 'sc001', 'And I couldn''t be happier.'),"
    "('chc002', 'sc001', 'sc002', 'Out of curiosity, I stepped into the entrance.'),"
    "('chc003', 'sc001', 'sc003', 'Out of uncertainty, I pedaled away with haste.'),"
    "('chc004', 'sc002', 'sc004', 'Despite knowing better, I entered through the front door.'),"
    "('chc005', 'sc002', 'sc008', 'Knowing better, I got out of the place.'),"
    "('chc006', 'sc003', 'sc024', '\"Honestly, not really...\"'),"
    "('chc007', 'sc003', 'sc025', '\"Yeah, I have a ton of questions...\"'),"
    "('chc008', 'sc004', 'sc005', 'An empty chair stood at the end of the hallway.'),"
    "('chc009', 'sc005', 'sc006', 'I chose to open the door to my left.'),"
    "('chc010', 'sc005', 'sc007', 'I chose to go upstairs.'),"
    "('chc011', 'sc006', 'sc015', 'But what greeted me when I opened the door was...'),"
    "('chc012', 'sc007', 'sc009', '....'),"
    "('chc013', 'sc009', 'sc010', 'I turned back down.'),"
    "('chc014', 'sc009', 'sc011', 'I.. kept on going up.'),"
    "('chc015', 'sc010', 'sc012', 'So I went down.'),"
    "('chc016', 'sc011', 'sc026', 'Until everything went dark.'),"
    "('chc017', 'sc012', 'sc022', 'Did the door unlock!?'),"
    "('chc018', 'sc013', 'sc014', '...'),"
    "('chc019', 'sc015', 'sc016', 'I turned back again, and instead of a door.'),"
    "('chc020', 'sc016', 'sc017', 'I checked the toilet'),"
    "('chc021', 'sc016', 'sc018', 'I went downstairs'),"
    "('chc022', 'sc017', 'sc020', 'There was nothing else of note, so I left the bathroom.'),"
    "('chc023', 'sc018', 'sc019', 'Did the door unlocked itself?'),"
    "('chc024', 'sc020', 'sc023', 'So that''s nice.'),"
    "('chc025', 'sc022', 'sc013', 'And I stepped out the doorway.'),"
    "('chc026', 'sc023', 'sc021', '...');";

    insertData(directory, "Scene", insert_scene);
    insertData(directory, "Line", insert_line);
    insertData(directory, "Choice", insert_choice);
    return 0;
}

// used one time to initialize tables (hopefully)
int createTable_VN(const char* directory)
{
    std::string create_player, create_scene, create_line, create_save, create_choice;

    create_scene  = "CREATE TABLE IF NOT EXISTS Scene("
                    "id_scene VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "title VARCHAR(30),"
                    "background_image TEXT);";

    create_line   = "CREATE TABLE IF NOT EXISTS Line("
                    "id_line VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "id_scene VARCHAR(8),"
                    "body_text TEXT ,"
                    "line_order INT(4),"
                    "FOREIGN KEY (id_scene) REFERENCES Scene(id_scene));";

    create_save   = "CREATE TABLE IF NOT EXISTS PlayerSave("
                    "id_save VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "name VARCHAR(30),"
                    "id_scene VARCHAR(8),"
                    "FOREIGN KEY (id_scene) REFERENCES Scene(id_scene));";

    // create_save   = "CREATE TABLE IF NOT EXISTS Player_Save("
    //                 "id_save VARCHAR(8) NOT NULL PRIMARY KEY,"
    //                 "id_player VARCHAR(8),"
    //                 "id_scene VARCHAR(8),"
    //                 "created_at DATETIME,"
    //                 "FOREIGN KEY (id_player) REFERENCES Player(id_player),"
    //                 "FOREIGN KEY (id_scene) REFERENCES Scene(id_scene));";
                    
    create_choice = "CREATE TABLE IF NOT EXISTS Choice("
                    "id_choice VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "id_current_scene VARCHAR(8),"
                    "id_next_scene VARCHAR(8) ,"
                    "body_text TEXT,"
                    "FOREIGN KEY (id_current_scene) REFERENCES Scene(id_scene),"
                    "FOREIGN KEY (id_next_scene) REFERENCES Scene(id_scene));";

    // createTable(directory, create_player);
    createTable(directory, create_scene);
    createTable(directory, create_line);
    createTable(directory, create_save);
    createTable(directory, create_choice);

    return 0;
}

} // namespace database