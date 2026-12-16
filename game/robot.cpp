#include "robot.h"
#include "faction.h"
#include "overload.h"
#include "status.h"
#include "slow.h"
#include "splash_attack.h"
#include "ranged_attack.h"
#include "heal.h"
#include "teleport.h"
#include <cstdlib>
#include <string>

unsigned int Robot::change_value(unsigned int limit, unsigned int value, int change) {
    int result = (int)value + change;
    if (result < 0)
        result = 0;
    if (result > (int)limit)
        result = (int)limit;
    return (unsigned int)result;
}

void Robot::up_rank() {
    rank += 1;
    max_health += 20;
    attack += 10;
    max_energy += 5;
    xp_for_upgrade += 50;
    max_speed += 1;
    unspent_ranks += 1;
}

unsigned int Robot::get_unspent_ranks() const {
    return unspent_ranks;
}

void Robot::spend_rank() {
    if (unspent_ranks > 0) unspent_ranks--;
}

void Robot::upgrade_ability(int index) {
    if (index >= 0 && index < (int)abilities.size()) {
        abilities[index]->upgrade();
    }
}

void Robot::add_random_ability() {
    if (abilities.size() >= 4) return;
    int roll = std::rand() % 4;
    std::string name = (roll == 0) ? "Splash Attack" : (roll == 1) ? "Ranged Attack" : (roll == 2) ? "Heal" : "Teleport";
    
    for (size_t i = 0; i < abilities.size(); i++) {
        if (std::string(abilities[i]->get_name()) == name) return;
    }
    
    if (roll == 0) add_ability(new SplashAttack(15, 10));
    else if (roll == 1) add_ability(new RangedAttack(20, 15));
    else if (roll == 2) add_ability(new Heal(20, 10));
    else if (roll == 3) add_ability(new Teleport(10));
}

Robot::Robot(unsigned int health, unsigned int attack_value, unsigned int energy, unsigned int xp, Faction faction_value, unsigned int speed, Position position_value) {
    if (health < 1)
        health = 1;

    max_health = health;
    health_now = max_health;
    attack = attack_value;
    max_energy = energy;
    energy_now = max_energy;
    xp_now = 0;

    if (xp < 1)
        xp = 1;

    xp_for_upgrade = xp;
    rank = 1;
    unspent_ranks = 0;
    faction = faction_value;
    max_speed = speed;
    speed_now = max_speed;
    position = position_value;
}

Robot::~Robot() {
    for (size_t i = 0; i < statuses.size(); i++)
        delete statuses[i];
    for (size_t i = 0; i < abilities.size(); i++)
        delete abilities[i];
}

void Robot::change_health(int amount) {
    if (amount < 0) {
        int current_damage = -amount;
        
        for (size_t i = 0; i < statuses.size(); i++) {
            current_damage = statuses[i]->absorb_damage(current_damage);
            if (current_damage == 0) break;
        }
        
        health_now = change_value(max_health, health_now, -current_damage);
    } else {
        health_now = change_value(max_health, health_now, amount);
    }
}

void Robot::change_attack(int amount) {
    attack = change_value(1000, attack, amount);
    if (attack < 1)
        attack = 1;
}

void Robot::change_energy(int amount) {
    energy_now = change_value(max_energy, energy_now, amount);
}

void Robot::change_xp(unsigned int amount) {
    xp_now += amount;
    
    while (xp_now >= xp_for_upgrade) {
        xp_now -= xp_for_upgrade;
        up_rank();
    }
}

void Robot::change_speed(int amount) {
    speed_now = change_value(max_speed, speed_now, amount);
}

void Robot::recover_speed() {
    change_speed((int)(max_speed * 0.5));
}

void Robot::recover_energy() {
    change_energy((int)(max_energy * 0.5));
}

void Robot::prepare_for_next_level() {
    for (size_t i = 0; i < statuses.size(); i++) {
        delete statuses[i];
    }

    statuses.clear();

    energy_now = max_energy;
    speed_now = max_speed;
}

bool Robot::is_hostile_to(const Robot& other) const {
    bool this_is_enemy = (faction == Faction::ENEMY);
    bool other_is_enemy = (other.get_faction() == Faction::ENEMY);
    return this_is_enemy != other_is_enemy;
}

bool Robot::is_slowed() const {
    for (size_t i = 0; i < statuses.size(); i++) {
        if (dynamic_cast<Slow*>(statuses[i]) != nullptr) return true;
    }
    return false;
}

void Robot::add_status(Status* status) {
    if (status != nullptr) {
        for (size_t i = 0; i < statuses.size(); i++) {
            if (statuses[i]->merge(*status)) {
                delete status;
                return;
            }
        }
        statuses.push_back(status);
        status->on_apply(*this);
    }
}

void Robot::on_turn_end() {
    for (size_t i = 0; i < statuses.size(); i++) {
        bool should_remove = statuses[i]->on_turn_end(*this);
        if (should_remove) {
            delete statuses[i];
            statuses.erase(statuses.begin() + i);
            i--;
        }
    }
}

void Robot::add_ability(Ability* ability) {
    if (ability != nullptr) {
        abilities.push_back(ability);
    }
}

int Robot::get_ability_count() const {
    return abilities.size();
}

bool Robot::ability_needs_target(int index) const {
    if (index < 0 || index >= static_cast<int>(abilities.size())) {
        return false;
    }

    return abilities[index]->needs_target();
}

const char* Robot::get_ability_name(int index) const {
    if (index >= 0 && index < (int)abilities.size()) {
        return abilities[index]->get_name();
    }
    return "None";
}

bool Robot::use_ability(int index, Field& field, Position target) {
    if (index < 0 || index >= (int)abilities.size()) return false;

    for (size_t i = 0; i < statuses.size(); i++) {
        if (dynamic_cast<Overload*>(statuses[i]) != nullptr) {
            delete statuses[i];
            statuses.erase(statuses.begin() + i);
            return false; 
        }
    }

    return abilities[index]->use(*this, field, target);
}

int Robot::get_status_count() const {
    return statuses.size();
}

const char* Robot::get_status_name(int index) const {
    if (index >= 0 && index < (int)statuses.size()) {
        return statuses[index]->get_name();
    }
    return "None";
}

Faction Robot::get_faction() const {
    return faction;
}

void Robot::interact(Robot& other) {
    if (energy_now < 20)
        return;
    change_energy(-20);

    if (is_hostile_to(other)) {
        other.change_health(-(int)attack);
        change_xp(25);
    } else {
        other.change_health((int)(attack * 0.5));
    }
}

Position Robot::get_position() const {
    return position;
}

void Robot::set_position(Position new_position) {
    position = new_position;
}

unsigned int Robot::get_health() const {
    return health_now;
}

unsigned int Robot::get_attack() const {
    return attack;
}

unsigned int Robot::get_energy() const {
    return energy_now;
}

unsigned int Robot::get_speed() const {
    return speed_now;
}

unsigned int Robot::get_max_health() const {
    return max_health;
}

unsigned int Robot::get_max_energy() const {
    return max_energy;
}

unsigned int Robot::get_experience() const {
    return xp_now;
}

unsigned int Robot::get_experience_to_rank() const {
    return xp_for_upgrade;
}

unsigned int Robot::get_rank() const {
    return rank;
}

unsigned int Robot::get_max_speed() const {
    return max_speed;
}

const std::vector<Ability*>& Robot::get_abilities() const {
    return abilities;
}

void Robot::clear_abilities() {
    for (size_t i = 0; i < abilities.size(); i++) {
        delete abilities[i];
    }

    abilities.clear();
}

const std::vector<Status*>& Robot::get_statuses() const {
    return statuses;
}

RobotState Robot::get_state() const {
    RobotState state;

    state.health = health_now;
    state.max_health = max_health;
    state.attack = attack;
    state.energy = energy_now;
    state.max_energy = max_energy;
    state.experience = xp_now;
    state.experience_to_rank = xp_for_upgrade;
    state.rank = rank;
    state.unspent_ranks = unspent_ranks;
    state.faction = faction;
    state.position = position;
    state.speed = speed_now;
    state.max_speed = max_speed;

    return state;
}

bool Robot::restore_state(const RobotState& state) {
    if (state.max_health == 0 || state.health > state.max_health || state.attack == 0 || state.max_energy == 0 || state.energy > state.max_energy || state.experience_to_rank == 0 || state.experience >= state.experience_to_rank || state.rank == 0 || state.max_speed == 0 || state.speed > state.max_speed || state.faction < ENEMY || state.faction > PLAYER) {
        return false;
    }

    health_now = state.health;
    max_health = state.max_health;
    attack = state.attack;
    energy_now = state.energy;
    max_energy = state.max_energy;
    xp_now = state.experience;
    xp_for_upgrade = state.experience_to_rank;
    rank = state.rank;
    unspent_ranks = state.unspent_ranks;
    faction = state.faction;
    position = state.position;
    speed_now = state.speed;
    max_speed = state.max_speed;

    return true;
}


bool Robot::is_player() const {
    return false;
}

unsigned int Robot::get_vision_radius() const {
    return 0;
}
