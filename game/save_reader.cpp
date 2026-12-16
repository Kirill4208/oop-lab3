#include "save_reader.h"
#include "field.h"
#include "cell.h"
#include "robot.h"
#include "player.h"
#include "bot.h"
#include "factory.h"
#include "faction.h"
#include "ability_factory.h"
#include "ability.h"
#include "status_factory.h"
#include "status.h"
#include <fstream>
#include <vector>
#include <string>
#include <memory>
#include <utility>

struct SaveReader::CellRecord {
    int passability;
    bool visible;
    bool known;
    std::vector<int> statuses;
};

struct SaveReader::FactoryRecord {
    Position position;
    unsigned int period;
    unsigned int moves_left;
};

struct SaveReader::AbilityRecord {
    int type;
    int first;
    int second;
    int third;
};

struct SaveReader::StatusRecord {
    int type;
    int first;
    int second;
};

struct SaveReader::RobotRecord {
    char kind;
    RobotState state;
    unsigned int vision_radius;
    std::vector<AbilityRecord> abilities;
    std::vector<StatusRecord> statuses;
};

struct SaveReader::SaveData {
    GameMode mode;
    int level_index;
    unsigned int turn_number;
    unsigned int height;
    unsigned int width;
    std::vector<std::vector<CellRecord>> cells;
    std::vector<FactoryRecord> factories;
    std::vector<RobotRecord> robots;
};

bool SaveReader::read_header(std::istream& input, SaveData& data) const {
    std::string signature;
    std::string section;
    int version;
    int mode_value;

    if (!(input >> signature >> version) || signature != "OOP_GAME_SAVE" || version != 1) return false;
    if (!(input >> section) || section != "SESSION" || !(input >> mode_value >> data.level_index >> data.turn_number >> data.height >> data.width)) return false;
    if (mode_value < 0 || mode_value > 2 || data.level_index < 0 || data.turn_number == 0 || data.height < 10 || data.height > 50 || data.width < 10 || data.width > 50) return false;
    if (mode_value == static_cast<int>(GameMode::Fixed) && data.level_index >= 2) return false;
    if (mode_value == static_cast<int>(GameMode::Random) && data.level_index >= 3) return false;

    data.mode = static_cast<GameMode>(mode_value);
    return static_cast<bool>(input >> section) && section == "CELLS";
}

bool SaveReader::read_cells(std::istream& input, SaveData& data) const {
    data.cells.assign(data.height, std::vector<CellRecord>(data.width));

    for (unsigned int row = 0; row < data.height; row++) {
        for (unsigned int column = 0; column < data.width; column++) {
            int passability;
            int visible;
            int known;
            int status_count;
            if (!(input >> passability >> visible >> known >> status_count)) return false;
            if (passability < 0 || passability > 5 || (visible != 0 && visible != 1) || (known != 0 && known != 1) || status_count < 0 || status_count > 2) return false;

            CellRecord& cell = data.cells[row][column];
            cell.passability = passability;
            cell.visible = visible != 0;
            cell.known = known != 0;

            for (int i = 0; i < status_count; i++) {
                int status_type;
                if (!(input >> status_type) || status_type < 0 || status_type > 3) return false;
                cell.statuses.push_back(status_type);
            }
        }
    }

    return true;
}

bool SaveReader::read_factories(std::istream& input, SaveData& data) const {
    std::string section;
    int factory_count;
    if (!(input >> section >> factory_count) || section != "FACTORIES" || factory_count < 0 || factory_count > static_cast<int>(data.height * data.width / 4)) return false;

    for (int i = 0; i < factory_count; i++) {
        FactoryRecord factory;
        long long period;
        long long moves_left;
        if (!(input >> factory.position.x >> factory.position.y >> period >> moves_left)) return false;
        if (factory.position.x < 0 || factory.position.y < 0 || factory.position.x + 1 >= static_cast<int>(data.height) || factory.position.y + 1 >= static_cast<int>(data.width) || period < 1 || period > 1000000 || moves_left < 1 || moves_left > period) return false;

        for (size_t j = 0; j < data.factories.size(); j++) {
            const Position& other = data.factories[j].position;
            if (factory.position.x < other.x + 2 && other.x < factory.position.x + 2 && factory.position.y < other.y + 2 && other.y < factory.position.y + 2) return false;
        }

        factory.period = static_cast<unsigned int>(period);
        factory.moves_left = static_cast<unsigned int>(moves_left);
        data.factories.push_back(factory);
    }

    return true;
}

bool SaveReader::read_robots(std::istream& input, SaveData& data) const {
    std::string section;
    int robot_count;
    if (!(input >> section >> robot_count) || section != "ROBOTS" || robot_count < 1 || robot_count > static_cast<int>(data.height * data.width)) return false;

    int player_count = 0;
    for (int i = 0; i < robot_count; i++) {
        RobotRecord robot = {};
        long long health;
        long long max_health;
        long long attack;
        long long energy;
        long long max_energy;
        long long experience;
        long long experience_to_rank;
        long long rank;
        long long unspent_ranks;
        long long speed;
        long long max_speed;
        int faction_value;

        if (!(input >> robot.kind) || (robot.kind != 'P' && robot.kind != 'B')) return false;
        if (!(input >> health >> max_health >> attack >> energy >> max_energy >> experience >> experience_to_rank >> rank >> unspent_ranks >> faction_value >> robot.state.position.x >> robot.state.position.y >> speed >> max_speed)) return false;
        if (health < 0 || max_health <= 0 || attack <= 0 || energy < 0 || max_energy <= 0 || experience < 0 || experience_to_rank <= 0 || rank <= 0 || unspent_ranks < 0 || speed < 0 || max_speed <= 0 || health > max_health || energy > max_energy || experience >= experience_to_rank || speed > max_speed || faction_value < ENEMY || faction_value > PLAYER) return false;
        if (!(input >> robot.vision_radius)) return false;

        robot.state.health = static_cast<unsigned int>(health);
        robot.state.max_health = static_cast<unsigned int>(max_health);
        robot.state.attack = static_cast<unsigned int>(attack);
        robot.state.energy = static_cast<unsigned int>(energy);
        robot.state.max_energy = static_cast<unsigned int>(max_energy);
        robot.state.experience = static_cast<unsigned int>(experience);
        robot.state.experience_to_rank = static_cast<unsigned int>(experience_to_rank);
        robot.state.rank = static_cast<unsigned int>(rank);
        robot.state.unspent_ranks = static_cast<unsigned int>(unspent_ranks);
        robot.state.faction = static_cast<Faction>(faction_value);
        robot.state.speed = static_cast<unsigned int>(speed);
        robot.state.max_speed = static_cast<unsigned int>(max_speed);

        if ((robot.kind == 'P' && robot.state.faction != PLAYER) || (robot.kind == 'B' && robot.state.faction == PLAYER)) return false;
        if ((robot.kind == 'P' && (robot.vision_radius == 0 || robot.vision_radius > 50)) || (robot.kind == 'B' && robot.vision_radius != 0)) return false;

        int ability_count;
        if (!(input >> ability_count) || ability_count < 0 || ability_count > 4) return false;
        for (int j = 0; j < ability_count; j++) {
            AbilityRecord ability;
            if (!(input >> ability.type >> ability.first >> ability.second >> ability.third)) return false;
            if (ability.type < 0 || ability.type > 3) return false;
            if (ability.type == static_cast<int>(AbilityType::SplashAttack) || ability.type == static_cast<int>(AbilityType::RangedAttack)) {
                if (ability.first <= 0 || ability.second <= 0 || ability.third <= 0 || ability.third > 50) return false;
            }
            else if (ability.type == static_cast<int>(AbilityType::Heal)) {
                if (ability.first <= 0 || ability.second <= 0 || ability.third != 0) return false;
            }
            else if (ability.type == static_cast<int>(AbilityType::Teleport)) {
                if (ability.first <= 0 || ability.second != 0 || ability.third != 0) return false;
            }
            robot.abilities.push_back(ability);
        }

        int status_count;
        if (!(input >> status_count) || status_count < 0 || status_count > 4) return false;
        for (int j = 0; j < status_count; j++) {
            StatusRecord status;
            if (!(input >> status.type >> status.first >> status.second)) return false;
            if (status.type < 0 || status.type > 3) return false;
            if (status.type == static_cast<int>(StatusType::Slow)) {
                if (status.first <= 0 || status.second != 0) return false;
            }
            else if (status.type == static_cast<int>(StatusType::Burn)) {
                if (status.first <= 0 || status.second <= 0) return false;
            }
            else if (status.type == static_cast<int>(StatusType::Shield)) {
                if (status.first < 0 || status.second != 0) return false;
            }
            else if (status.type == static_cast<int>(StatusType::Overload)) {
                if (status.first != 0 || status.second != 0) return false;
            }
            for (size_t k = 0; k < robot.statuses.size(); k++) if (robot.statuses[k].type == status.type) return false;
            robot.statuses.push_back(status);
        }

        if (robot.state.position.x < 0 || robot.state.position.y < 0 || robot.state.position.x >= static_cast<int>(data.height) || robot.state.position.y >= static_cast<int>(data.width)) return false;
        if (robot.kind == 'P') player_count++;
        for (size_t j = 0; j < data.robots.size(); j++) if (data.robots[j].state.position.is_equal(robot.state.position)) return false;
        data.robots.push_back(robot);
    }

    if (player_count != 1) return false;
    if (!(input >> section) || section != "END") return false;
    std::string extra;
    if (input >> extra) return false;

    return true;
}

bool SaveReader::build_field(const SaveData& data, LoadedGame& loaded_game) const {
    std::unique_ptr<Field> field(new Field(data.height, data.width));

    for (size_t i = 0; i < data.factories.size(); i++) {
        Factory* factory = new Factory(data.factories[i].position, data.factories[i].period);
        if (!field->add_factory(factory)) {
            delete factory;
            return false;
        }
        if (!factory->restore_moves_until_create(data.factories[i].moves_left)) return false;
    }

    for (unsigned int row = 0; row < data.height; row++) {
        for (unsigned int column = 0; column < data.width; column++) {
            Cell& cell = field->get_cell(Position(row, column));
            const CellRecord& record = data.cells[row][column];
            cell.set_passability(record.passability);
            cell.set_visible(record.visible);
            cell.set_known(record.known);
            cell.clear_statuses();
            for (size_t i = 0; i < record.statuses.size(); i++) cell.add_status_type(record.statuses[i]);
        }
    }

    for (size_t i = 0; i < data.factories.size(); i++) {
        Position position = data.factories[i].position;
        for (int row = 0; row < 2; row++) {
            for (int column = 0; column < 2; column++) {
                Position cell_position(position.x + row, position.y + column);
                if (field->get_factory_at(cell_position) == nullptr || field->get_cell(cell_position).get_passability() != 0) return false;
            }
        }
    }

    AbilityFactory ability_factory;
    StatusFactory status_factory;

    for (size_t i = 0; i < data.robots.size(); i++) {
        const RobotRecord& record = data.robots[i];
        Robot* robot = nullptr;
        if (record.kind == 'P') robot = new Player(record.state.position, record.vision_radius);
        else robot = new Bot(record.state.position, record.state.faction, false);

        if (!robot->restore_state(record.state)) {
            delete robot;
            return false;
        }

        for (size_t j = 0; j < record.abilities.size(); j++) {
            const AbilityRecord& ability = record.abilities[j];
            Ability* created = ability_factory.create(static_cast<AbilityType>(ability.type), ability.first, ability.second, ability.third);
            if (created == nullptr) {
                delete robot;
                return false;
            }
            robot->add_ability(created);
        }

        for (size_t j = 0; j < record.statuses.size(); j++) {
            const StatusRecord& status = record.statuses[j];
            Status* created = status_factory.create(static_cast<StatusType>(status.type), status.first, status.second);
            if (created == nullptr) {
                delete robot;
                return false;
            }
            robot->add_status(created);
        }

        if (!field->add_robot(robot)) {
            delete robot;
            return false;
        }
    }

    LoadedGame candidate(std::move(field), data.mode, data.level_index, data.turn_number);
    if (candidate.get_player() == nullptr) return false;
    loaded_game = std::move(candidate);
    return true;
}

bool SaveReader::load(const std::string& file_name, LoadedGame& loaded_game) const {
    if (file_name.empty()) return false;

    std::ifstream input(file_name.c_str());
    if (!input.is_open()) return false;

    SaveData data = {};
    if (!read_header(input, data)) return false;
    if (!read_cells(input, data)) return false;
    if (!read_factories(input, data)) return false;
    if (!read_robots(input, data)) return false;

    return build_field(data, loaded_game);
}
