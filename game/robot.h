#ifndef ROBOT_H
#define ROBOT_H

#include <vector>
#include "ability.h" 
#include "position.h"
#include "status.h"
#include "faction.h"
#include "robot_state.h"


class Robot {
private:
    unsigned int health_now;
    unsigned int max_health;
    unsigned int attack;
    unsigned int energy_now;
    unsigned int max_energy;
    unsigned int xp_now;
    unsigned int xp_for_upgrade;
    unsigned int rank;
    unsigned int unspent_ranks;
    Faction faction;
    Position position;
    unsigned int speed_now;
    unsigned int max_speed;

    std::vector<Status*> statuses;
    std::vector<Ability*> abilities;

    unsigned int change_value(unsigned int limit, unsigned int value, int change);
    void up_rank();

public:
    Robot(unsigned int health, unsigned int attack_value, unsigned int energy, unsigned int xp, Faction faction_value, unsigned int speed, Position position_value);
    virtual ~Robot();

    void change_health(int amount);
    void change_attack(int amount);
    void change_energy(int amount);
    void change_xp(unsigned int amount);
    void change_speed(int amount);
    void recover_speed();
    void recover_energy();
    void prepare_for_next_level();

    bool is_hostile_to(const Robot& other) const;
    bool is_slowed() const;

    void add_status(Status* status);
    void on_turn_end();

    void add_ability(Ability* ability);
    bool use_ability(int index, Field& field, Position target);
    int get_ability_count() const;
    const char* get_ability_name(int index) const;
    bool ability_needs_target(int index) const;

    unsigned int get_unspent_ranks() const;
    void spend_rank();
    void upgrade_ability(int index);
    void add_random_ability();

    int get_status_count() const;
    const char* get_status_name(int index) const;

    Faction get_faction() const;
    void interact(Robot& other);
    Position get_position() const;
    void set_position(Position new_position);

    unsigned int get_health() const;
    unsigned int get_attack() const;
    unsigned int get_energy() const;
    unsigned int get_speed() const;
    unsigned int get_max_health() const;
    unsigned int get_max_energy() const;
    unsigned int get_experience() const;
    unsigned int get_experience_to_rank() const;
    unsigned int get_rank() const;
    unsigned int get_max_speed() const;

    const std::vector<Ability*>& get_abilities() const;
    void clear_abilities();
    const std::vector<Status*>& get_statuses() const;

    virtual bool is_player() const;
    virtual unsigned int get_vision_radius() const;

    RobotState get_state() const;
    bool restore_state(const RobotState& state);
};

#endif
