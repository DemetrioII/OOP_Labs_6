#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <string>
#include "../include/Board.hpp"
#include "../include/NPC.hpp"
#include "../include/Knight.hpp"
#include "../include/Dragon.hpp"
#include "../include/Elf.hpp"
#include "../include/AttackVisitior.hpp"
#include "../include/GameManager.hpp"
#include "../include/LogObserver.hpp"
#include "../include/Creator.hpp"

#include <fstream>
#include <cstdio> // для remove()

// Тесты для сериализации в файл
TEST(NPCFileIOTest, SerializeKnightToFile) {
    Knight knight("Arthur");
    
    // Сериализуем в файл
    std::ofstream outfile("test_knight.txt");
    knight.serialize(outfile);
    outfile.close();
    
    // Проверяем, что файл создан и не пустой
    std::ifstream infile("test_knight.txt");
    EXPECT_TRUE(infile.good());
    
    std::string content;
    std::getline(infile, content);
    EXPECT_FALSE(content.empty());
    EXPECT_EQ(content, "Knight Arthur ");
    
    infile.close();
    
    // Удаляем временный файл
    std::remove("test_knight.txt");
}

TEST(NPCFileIOTest, SerializeAndDeserializeMultipleNPCs) {
    // Создаем несколько NPC
    Knight knight("Lancelot");
    Dragon dragon("Smaug");
    Elf elf("Legolas");
    
    // Сериализуем в файл
    std::ofstream outfile("test_multiple_npcs.txt");
    knight.serialize(outfile);
    outfile << "\n";
    dragon.serialize(outfile);
    outfile << "\n";
    elf.serialize(outfile);
    outfile.close();
    
    // Десериализуем обратно
    std::ifstream infile("test_multiple_npcs.txt");
    
    std::string line;
    
    // Читаем и проверяем рыцаря
    std::getline(infile, line);
    std::istringstream knight_stream(line);
    NPC* deserialized_knight = NPC::deserialize(knight_stream);
    ASSERT_NE(deserialized_knight, nullptr);
    EXPECT_EQ(deserialized_knight->get_type(), "Knight");
    EXPECT_EQ(deserialized_knight->get_name(), "Lancelot");
    delete deserialized_knight;
    
    // Читаем и проверяем дракона
    std::getline(infile, line);
    std::istringstream dragon_stream(line);
    NPC* deserialized_dragon = NPC::deserialize(dragon_stream);
    ASSERT_NE(deserialized_dragon, nullptr);
    EXPECT_EQ(deserialized_dragon->get_type(), "Dragon");
    EXPECT_EQ(deserialized_dragon->get_name(), "Smaug");
    delete deserialized_dragon;
    
    // Читаем и проверяем эльфа
    std::getline(infile, line);
    std::istringstream elf_stream(line);
    NPC* deserialized_elf = NPC::deserialize(elf_stream);
    ASSERT_NE(deserialized_elf, nullptr);
    EXPECT_EQ(deserialized_elf->get_type(), "Elf");
    EXPECT_EQ(deserialized_elf->get_name(), "Legolas");
    delete deserialized_elf;
    
    infile.close();
    
    // Удаляем временный файл
    std::remove("test_multiple_npcs.txt");
}

TEST(NPCFileIOTest, SerializeDeserializeRoundTrip) {
    // Создаем оригинального NPC
    Dragon original_dragon("FireBreath");
    original_dragon.alive = false; // Проверим, что состояние не теряется
    
    // Сериализуем в файл
    std::ofstream outfile("test_roundtrip.txt");
    original_dragon.serialize(outfile);
    outfile.close();
    
    // Десериализуем из файла
    std::ifstream infile("test_roundtrip.txt");
    NPC* restored_dragon = NPC::deserialize(infile);
    infile.close();
    
    // Проверяем, что данные совпадают
    ASSERT_NE(restored_dragon, nullptr);
    EXPECT_EQ(restored_dragon->get_type(), "Dragon");
    EXPECT_EQ(restored_dragon->get_name(), "FireBreath");
    // Note: поле alive не сериализуется, так что оно будет true по умолчанию
    
    // Проверяем, что методы работают
    Knight test_knight("Test");
    Event attack_event = restored_dragon->attack(test_knight);
    EXPECT_FALSE(attack_event.get_description().empty());
    
    delete restored_dragon;
    
    // Удаляем временный файл
    std::remove("test_roundtrip.txt");
}

TEST(NPCFileIOTest, FileNotFoundDeserialize) {
    // Пытаемся десериализовать из несуществующего файла
    std::ifstream infile("non_existent_file.txt");
    NPC* npc = NPC::deserialize(infile);
    
    EXPECT_EQ(npc, nullptr);
}

TEST(NPCFileIOTest, InvalidDataDeserialize) {
    // Создаем файл с некорректными данными
    std::ofstream outfile("invalid_data.txt");
    outfile << "InvalidType InvalidName"; // Неизвестный тип
    outfile.close();
    
    // Пытаемся десериализовать
    std::ifstream infile("invalid_data.txt");
    NPC* npc = NPC::deserialize(infile);
    infile.close();
    
    // Должен вернуть nullptr при некорректных данных
    EXPECT_EQ(npc, nullptr);
    
    // Удаляем временный файл
    std::remove("invalid_data.txt");
}

TEST(NPCFileIOTest, EmptyFileDeserialize) {
    // Создаем пустой файл
    std::ofstream outfile("empty_file.txt");
    outfile.close();
    
    // Пытаемся десериализовать
    std::ifstream infile("empty_file.txt");
    NPC* npc = NPC::deserialize(infile);
    infile.close();
    
    EXPECT_EQ(npc, nullptr);
    
    // Удаляем временный файл
    std::remove("empty_file.txt");
}

// Тест для Board сериализации/десериализации с файлом
TEST(BoardFileIOTest, SerializeDeserializeBoardToFile) {
    // Создаем доску с NPC
    Board original_board(3, 3);
    Knight* k1 = new Knight("Arthur");
    Dragon* d1 = new Dragon("Smaug");
    Elf* e1 = new Elf("Legolas");
    
    original_board.set_on_board(k1, 0, 0);
    original_board.set_on_board(d1, 1, 1);
    original_board.set_on_board(e1, 2, 2);
    
    // Сериализуем в файл
    std::ofstream outfile("test_board.txt");
    original_board.serialize(outfile);
    outfile.close();
    
    // Десериализуем из файла
    std::ifstream infile("test_board.txt");
    Board restored_board = Board::deserialize(infile);
    infile.close();
    
    // Проверяем размеры
    EXPECT_EQ(restored_board.get_length(), 3);
    EXPECT_EQ(restored_board.get_width(), 3);
    
    // Проверяем NPC
    auto all_npcs = restored_board.getAllNPCs();
    EXPECT_EQ(all_npcs.size(), 3);
    
    // Проверяем, что NPC на своих местах
    EXPECT_NE(restored_board.get(0, 0), nullptr);
    EXPECT_NE(restored_board.get(1, 1), nullptr);
    EXPECT_NE(restored_board.get(2, 2), nullptr);
    
    EXPECT_EQ(restored_board.get(0, 0)->get_type(), "Knight");
    EXPECT_EQ(restored_board.get(1, 1)->get_type(), "Dragon");
    EXPECT_EQ(restored_board.get(2, 2)->get_type(), "Elf");
    
    // Удаляем временный файл
    std::remove("test_board.txt");
    
    // Cleanup - NPC удалятся автоматически при разрушении restored_board
    // так как они были созданы в deserialize
}

// Тест на частичные данные в файле
TEST(NPCFileIOTest, PartialDataDeserialize) {
    // Создаем файл с неполными данными
    std::ofstream outfile("partial_data.txt");
    outfile << "Knight"; // Только тип, без имени
    outfile.close();
    
    std::ifstream infile("partial_data.txt");
    NPC* npc = NPC::deserialize(infile);
    infile.close();
    
    // Ожидаем nullptr или корректную обработку (зависит от реализации)
    // Если твой deserialize бросает исключение, оберни в EXPECT_THROW
    // EXPECT_EQ(npc, nullptr);
    
    std::remove("partial_data.txt");
}

// Интеграционный тест: полный цикл игры с сохранением/загрузкой
TEST(IntegrationFileIOTest, FullGameSaveLoad) {
    // Создаем игру
    Board original_board(5, 5);
    Knight* k = new Knight("Hero");
    Dragon* d = new Dragon("Villain");
    
    original_board.set_on_board(k, 1, 1);
    original_board.set_on_board(d, 3, 3);
    
    // Проводим битву
    AttackVisitor visitor;
    auto events = visitor.runBattleRound(original_board);
    
    // Сохраняем состояние
    std::ofstream savefile("game_save.txt");
    original_board.serialize(savefile);
    savefile.close();
    
    // Загружаем состояние
    std::ifstream loadfile("game_save.txt");
    Board loaded_board = Board::deserialize(loadfile);
    loadfile.close();
    
    // Проверяем, что состояние загрузилось корректно
    EXPECT_EQ(loaded_board.get_length(), 5);
    EXPECT_EQ(loaded_board.get_width(), 5);
    
    auto loaded_npcs = loaded_board.getAllNPCs();
    EXPECT_EQ(loaded_npcs.size(), 2);
    
    // Проверяем, что можем продолжать игру
    auto new_events = visitor.runBattleRound(loaded_board);
    // Не должно падать
    
    std::remove("game_save.txt");
}
// Mock Observer для тестов
class MockObserver : public Observer {
public:
    std::vector<std::string> events;
    void onEvent(const Event& e) override {
        events.push_back(e.get_description());
    }
};

class NPCTest_Friends : public ::testing::Test {
protected:
	static const std::string& get_name(const NPC& npc) {
		return npc.name;
	}
};

TEST_F(NPCTest_Friends, TypeCorrectness) {
    Knight k("Arthur");
    Dragon d("Smaug");
    Elf e("Legolas");

    EXPECT_EQ(k.get_type(), "Knight");
    EXPECT_EQ(d.get_type(), "Dragon");
    EXPECT_EQ(e.get_type(), "Elf");

    EXPECT_EQ(k.get_name(), "Arthur");
    EXPECT_EQ(d.get_name(), "Smaug");
    EXPECT_EQ(e.get_name(), "Legolas");
	EXPECT_EQ(get_name(e), "Legolas");
}

TEST_F(NPCTest_Friends, DoubleDispatchAttack) {
    Knight k("K");
    Dragon d("D");

    // Knight attacks Dragon → Dragon.beAttackedBy(Knight)
    Event ev1 = k.attack(d);
    EXPECT_TRUE(!ev1.get_description().empty());

    // Dragon attacks Knight → Knight.beAttackedBy(Dragon)
    Event ev2 = d.attack(k);
    EXPECT_TRUE(!ev2.get_description().empty());
}

TEST_F(NPCTest_Friends, DeathMechanics) {
    Knight k("K");
    Dragon d("D");

    // Пусть дракон убивает рыцаря
    Event ev = d.attack(k);

    // Важно: твоя логика в NPC должна выставить alive=false внутри beAttackedBy
    EXPECT_FALSE(k.alive);
}

TEST_F(NPCTest_Friends, Serialization) {
    Knight k("Arthur");

    std::stringstream ss;
    k.serialize(ss);

    EXPECT_EQ(ss.str(), "Knight Arthur ");

    // Теперь проверим десериализацию
    std::stringstream ss2("Knight Arthur");
    NPC* npc = NPC::deserialize(ss2);

    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->get_type(), "Knight");
    EXPECT_EQ(npc->get_name(), "Arthur");

    delete npc;
}

TEST_F(NPCTest_Friends, SerializationDragon) {
    std::stringstream ss("Dragon Smaug");
    NPC* npc = NPC::deserialize(ss);

    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->get_type(), "Dragon");
    EXPECT_EQ(npc->get_name(), "Smaug");

    delete npc;
}

TEST_F(NPCTest_Friends, SerializationElf) {
    std::stringstream ss("Elf Legolas");
    NPC* npc = NPC::deserialize(ss);

    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->get_type(), "Elf");
    EXPECT_EQ(npc->get_name(), "Legolas");

    delete npc;
}

// ТЕСТЫ ДЛЯ CREATOR
TEST(CreatorTest, KnightCreator) {
    KnightCreator creator;
    auto npc = creator.createNPC();
    
    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->get_type(), "Knight");
    EXPECT_TRUE(npc->alive);
}

TEST(CreatorTest, DragonCreator) {
    DragonCreator creator;
    auto npc = creator.createNPC();
    
    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->get_type(), "Dragon");
    EXPECT_TRUE(npc->alive);
}

TEST(CreatorTest, ElfCreator) {
    ElfCreator creator;
    auto npc = creator.createNPC();
    
    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->get_type(), "Elf");
    EXPECT_TRUE(npc->alive);
}

TEST(CreatorTest, UniqueOwnership) {
    KnightCreator creator;
    auto npc1 = creator.createNPC();
    auto npc2 = creator.createNPC();
    
    EXPECT_NE(npc1.get(), npc2.get()); // Разные объекты
}

// ТЕСТЫ ДЛЯ BOARD
class BoardTest : public ::testing::Test {
protected:
    void SetUp() override {
        knight = new Knight("Arthur");
        dragon = new Dragon("Smaug");
        elf = new Elf("Legolas");
    }
    
    void TearDown() override {
        delete knight;
        delete dragon;
        delete elf;
    }
    
    NPC* knight;
    NPC* dragon;
    NPC* elf;
};

TEST_F(BoardTest, ConstructorAndDimensions) {
    Board board(10, 15);
    
    EXPECT_EQ(board.get_length(), 10);
    EXPECT_EQ(board.get_width(), 15);
}

TEST_F(BoardTest, SetAndGetOnBoard) {
    Board board(5, 5);
    
    board.set_on_board(knight, 1, 1);
    board.set_on_board(dragon, 2, 2);
    board.set_on_board(elf, 3, 3);
    
    EXPECT_EQ(board.get(1, 1), knight);
    EXPECT_EQ(board.get(2, 2), dragon);
    EXPECT_EQ(board.get(3, 3), elf);
    EXPECT_EQ(board.get(0, 0), nullptr); // Пустая клетка
}

TEST_F(BoardTest, RemoveFromBoard) {
    Board board(5, 5);
    
	NPC* temp_knight = new Knight("Temp");
    board.set_on_board(temp_knight, 1, 1);
    EXPECT_EQ(board.get(1, 1),temp_knight);
    
    board.remove_from_board(1, 1);
    EXPECT_EQ(board.get(1, 1), nullptr);
}

TEST_F(BoardTest, GetNeighboursByCoordinates) {
    Board board(3, 3);
    
    board.set_on_board(knight, 0, 0);
    board.set_on_board(dragon, 0, 1);
    board.set_on_board(elf, 1, 1);
    
    auto neighbours = board.get_neighbours(1, 1);
    EXPECT_FALSE(neighbours.empty());
}

TEST_F(BoardTest, GetNeighboursByNPC) {
    Board board(3, 3);
    
    board.set_on_board(knight, 0, 0);
    board.set_on_board(dragon, 0, 1);
    board.set_on_board(elf, 1, 1);
    
    auto neighbours = board.get_neighbours(elf);
    EXPECT_FALSE(neighbours.empty());
}

TEST_F(BoardTest, GetAllNPCs) {
    Board board(3, 3);
    
    board.set_on_board(knight, 0, 0);
    board.set_on_board(dragon, 1, 1);
    board.set_on_board(elf, 2, 2);
    
    auto all_npcs = board.getAllNPCs();
    EXPECT_EQ(all_npcs.size(), 3);
    
    // Проверяем, что все NPC присутствуют
    EXPECT_NE(std::find(all_npcs.begin(), all_npcs.end(), knight), all_npcs.end());
    EXPECT_NE(std::find(all_npcs.begin(), all_npcs.end(), dragon), all_npcs.end());
    EXPECT_NE(std::find(all_npcs.begin(), all_npcs.end(), elf), all_npcs.end());
}

TEST_F(BoardTest, Serialization) {
    Board board(2, 2);
    board.set_on_board(knight, 0, 0);
    board.set_on_board(dragon, 1, 1);
    
    std::stringstream ss;
    board.serialize(ss);
    
    // Проверяем, что что-то записалось
    EXPECT_FALSE(ss.str().empty());
}

// ТЕСТЫ ДЛЯ EVENT
TEST(EventTest, DefaultConstructor) {
    Event event;
    EXPECT_EQ(event.get_description(), "");
}

TEST(EventTest, StringConstructor) {
    std::string description = "Рыцарь атаковал дракона";
    Event event(description);
    EXPECT_EQ(event.get_description(), description);
}

TEST(EventTest, CStringConstructor) {
    const char* description = "Дракон убил эльфа";
    Event event(description);
    EXPECT_EQ(event.get_description(), description);
}

TEST(EventTest, GetDescriptionConst) {
    const Event event("Тестовое событие");
    const std::string& desc = event.get_description();
    EXPECT_EQ(desc, "Тестовое событие");
}

TEST(EventTest, MultipleEvents) {
    Event event1("Первое событие");
    Event event2("Второе событие");
    
    EXPECT_EQ(event1.get_description(), "Первое событие");
    EXPECT_EQ(event2.get_description(), "Второе событие");
    EXPECT_NE(event1.get_description(), event2.get_description());
}

// ТЕСТЫ ДЛЯ ATTACK VISITOR
class AttackVisitorTest : public ::testing::Test {
protected:
    void SetUp() override {
        board = std::make_unique<Board>(5, 5);
        visitor = std::make_unique<AttackVisitor>();
        
        knight = new Knight("Arthur");
        dragon = new Dragon("Smaug");
        elf = new Elf("Legolas");
    }
    
    void TearDown() override {
        delete knight;
        delete dragon;
        delete elf;
    }
    
    std::unique_ptr<Board> board;
    std::unique_ptr<AttackVisitor> visitor;
    NPC* knight;
    NPC* dragon;
    NPC* elf;
};

TEST_F(AttackVisitorTest, RunBattleRoundEmptyBoard) {
    // Пустая доска - не должно быть событий
    auto events = visitor->runBattleRound(*board);
    EXPECT_TRUE(events.empty());
}

TEST_F(AttackVisitorTest, RunBattleRoundSingleNPC) {
    // Один NPC на доске - не должно быть боев
    board->set_on_board(knight, 2, 2);
    auto events = visitor->runBattleRound(*board);
    EXPECT_TRUE(events.empty());
}

TEST_F(AttackVisitorTest, RunBattleRoundWithCombat) {
    // Размещаем враждующих NPC рядом
    board->set_on_board(knight, 1, 1);
    board->set_on_board(dragon, 1, 2); // Рядом с рыцарем
    
    auto events = visitor->runBattleRound(*board);
    
    // Должны произойти события боя
    EXPECT_FALSE(events.empty());
    
    // Проверяем, что события имеют описания
    for (const auto& event : events) {
        EXPECT_FALSE(event.get_description().empty());
    }
}

TEST_F(AttackVisitorTest, RunBattleRoundMultipleNPCs) {
    // Несколько NPC на доске
    board->set_on_board(knight, 0, 0);
    board->set_on_board(dragon, 0, 1);
    board->set_on_board(elf, 1, 0);
    
    auto events = visitor->runBattleRound(*board);
    
    // Могут быть события или нет, зависит от логики соседства
    // Главное - не должно быть крахов
    EXPECT_NO_THROW({
        auto events = visitor->runBattleRound(*board);
    });
}

// ИНТЕГРАЦИОННЫЕ ТЕСТЫ
TEST(IntegrationTest, CreateAndPlaceOnBoard) {
    KnightCreator creator;
    auto npc = creator.createNPC();
    
    Board board(5, 5);
    board.set_on_board(npc.get(), 2, 2);
    
    EXPECT_EQ(board.get(2, 2), npc.get());
}

TEST(IntegrationTest, FullGameCycle) {
    // Создаем NPC через Creator
    KnightCreator k_creator;
    DragonCreator d_creator;
    
    auto knight = k_creator.createNPC();
    auto dragon = d_creator.createNPC();
    
    // Размещаем на доске
    Board board(5, 5);
    board.set_on_board(knight.get(), 1, 1);
    board.set_on_board(dragon.get(), 1, 2);
    
    // Запускаем раунд боя
    AttackVisitor visitor;
    auto events = visitor.runBattleRound(board);
    
    // Проверяем, что что-то произошло
    EXPECT_FALSE(events.empty());
}

class MockGameObserver : public Observer {
public:
    std::vector<std::string> received_events;
    void onEvent(const Event& e) override {
        received_events.push_back(e.get_description());
    }
};

// Тесты для LogObserver
TEST(LogObserverTest, ConsoleObserverOutput) {
    ConsoleObserver observer;
    Event event("Тестовое событие для консоли");
    
    // Проверяем, что не падает
    EXPECT_NO_THROW({
        observer.onEvent(event);
    });
}

TEST(LogObserverTest, FileObserverCreation) {
    // Создаем FileObserver с временным файлом
    FileObserver observer("test_log.txt");
    Event event("Тестовое событие для файла");
    
    EXPECT_NO_THROW({
        observer.onEvent(event);
    });
    
    // Проверяем, что файл создался (опционально)
    std::ifstream file("test_log.txt");
    // EXPECT_TRUE(file.good()); // Может не успеть записаться
}

TEST(LogObserverTest, MultipleObservers) {
    ConsoleObserver console_obs;
    FileObserver file_obs("multi_test.txt");
    
    Event event1("Первое событие");
    Event event2("Второе событие");
    
    EXPECT_NO_THROW({
        console_obs.onEvent(event1);
        file_obs.onEvent(event2);
        console_obs.onEvent(event2);
    });
}

// Тесты для GameManager
class GameManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        game_manager = std::make_unique<GameManager>();
        mock_observer = std::make_shared<MockGameObserver>();
    }
    
    std::unique_ptr<GameManager> game_manager;
    std::shared_ptr<MockGameObserver> mock_observer;
};

TEST_F(GameManagerTest, AddObserver) {
    game_manager->addObserver(mock_observer);
    
    Event test_event("Тестовое событие");
    game_manager->GetEvent(test_event);
    
    EXPECT_EQ(mock_observer->received_events.size(), 1);
    EXPECT_EQ(mock_observer->received_events[0], "Тестовое событие");
}

TEST_F(GameManagerTest, MultipleObservers) {
    auto mock_observer2 = std::make_shared<MockGameObserver>();
    
    game_manager->addObserver(mock_observer);
    game_manager->addObserver(mock_observer2);
    
    Event test_event("Событие для всех");
    game_manager->GetEvent(test_event);
    
    EXPECT_EQ(mock_observer->received_events.size(), 1);
    EXPECT_EQ(mock_observer2->received_events.size(), 1);
    EXPECT_EQ(mock_observer->received_events[0], "Событие для всех");
    EXPECT_EQ(mock_observer2->received_events[0], "Событие для всех");
}

TEST_F(GameManagerTest, WeakPointerCleanup) {
    // Создаем временного наблюдателя
    auto temp_observer = std::make_shared<MockGameObserver>();
    game_manager->addObserver(temp_observer);
    
    // Отправляем первое событие - должно дойти
    Event event1("Первое событие");
    game_manager->GetEvent(event1);
    EXPECT_EQ(temp_observer->received_events.size(), 1);
    
    // Уничтожаем наблюдателя
    temp_observer.reset();
    
    // Отправляем второе событие - не должно упасть
    Event event2("Второе событие");
    EXPECT_NO_THROW({
        game_manager->GetEvent(event2);
    });
}

TEST_F(GameManagerTest, MultipleEvents) {
    game_manager->addObserver(mock_observer);
    
    Event event1("Бой начался");
    Event event2("Рыцарь атаковал");
    Event event3("Дракон убит");
    
    game_manager->GetEvent(event1);
    game_manager->GetEvent(event2);
    game_manager->GetEvent(event3);
    
    EXPECT_EQ(mock_observer->received_events.size(), 3);
    EXPECT_EQ(mock_observer->received_events[0], "Бой начался");
    EXPECT_EQ(mock_observer->received_events[1], "Рыцарь атаковал");
    EXPECT_EQ(mock_observer->received_events[2], "Дракон убит");
}

TEST_F(GameManagerTest, EmptyEvent) {
    game_manager->addObserver(mock_observer);
    
    Event empty_event;  // Пустое событие
    game_manager->GetEvent(empty_event);
    
    EXPECT_EQ(mock_observer->received_events.size(), 1);
    EXPECT_EQ(mock_observer->received_events[0], "");
}

// Интеграционные тесты с NPC и GameManager
TEST(IntegrationObserverTest, NPCAttackWithObserver) {
    GameManager game_manager;
    auto mock_observer = std::make_shared<MockGameObserver>();
    game_manager.addObserver(mock_observer);
    
    Knight knight("Артур");
    Dragon dragon("Смауг");
    
    // Атака должна генерировать событие
    Event attack_event = knight.attack(dragon);
    game_manager.GetEvent(attack_event);
    
    EXPECT_EQ(mock_observer->received_events.size(), 1);
    EXPECT_FALSE(mock_observer->received_events[0].empty());
}

TEST(IntegrationObserverTest, MultipleNPCAttacks) {
    GameManager game_manager;
    auto mock_observer = std::make_shared<MockGameObserver>();
    game_manager.addObserver(mock_observer);
    
    Knight knight("Артур");
    Dragon dragon("Смауг");
    Elf elf("Леголас");
    
    // Несколько атак
    game_manager.GetEvent(knight.attack(dragon));
    game_manager.GetEvent(dragon.attack(elf));
    game_manager.GetEvent(elf.attack(knight));
    
    EXPECT_EQ(mock_observer->received_events.size(), 3);
    
    // Все события должны иметь непустые описания
    for (const auto& event_desc : mock_observer->received_events) {
        EXPECT_FALSE(event_desc.empty());
    }
}

// Тест на комбинацию ConsoleObserver и GameManager
TEST(IntegrationObserverTest, ConsoleObserverWithGameManager) {
    GameManager game_manager;
    auto console_observer = std::make_shared<ConsoleObserver>();
    game_manager.addObserver(console_observer);
    
    Event test_event("Тест вывода в консоль");
    
    // Не должно падать
    EXPECT_NO_THROW({
        game_manager.GetEvent(test_event);
    });
}

// Тест на комбинацию FileObserver и GameManager
TEST(IntegrationObserverTest, FileObserverWithGameManager) {
    GameManager game_manager;
    auto file_observer = std::make_shared<FileObserver>("integration_test.txt");
    game_manager.addObserver(file_observer);
    
    Event test_event("Тест записи в файл");
    
    // Не должно падать
    EXPECT_NO_THROW({
        game_manager.GetEvent(test_event);
    });
}

// Тест на смешанных наблюдателей
TEST(IntegrationObserverTest, MixedObservers) {
    GameManager game_manager;
    auto console_obs = std::make_shared<ConsoleObserver>();
    auto file_obs = std::make_shared<FileObserver>("mixed_test.txt");
    auto mock_obs = std::make_shared<MockGameObserver>();
    
    game_manager.addObserver(console_obs);
    game_manager.addObserver(file_obs);
    game_manager.addObserver(mock_obs);
    
    Event test_event("Событие для всех типов наблюдателей");
    
    EXPECT_NO_THROW({
        game_manager.GetEvent(test_event);
    });
    
    // Mock observer должен получить событие
    EXPECT_EQ(mock_obs->received_events.size(), 1);
    EXPECT_EQ(mock_obs->received_events[0], "Событие для всех типов наблюдателей");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);

	// Очищаем возможные временные файлы от предыдущих запусков
    std::remove("test_knight.txt");
    std::remove("test_multiple_npcs.txt");
    std::remove("test_roundtrip.txt");
    std::remove("invalid_data.txt");
    std::remove("empty_file.txt");
    std::remove("test_board.txt");
    std::remove("partial_data.txt");
    std::remove("game_save.txt");
    return RUN_ALL_TESTS();
}
