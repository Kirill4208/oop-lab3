#include "splash_attack.h"
#include "robot.h"
#include "field.h"
#include "overload.h"
#include <ostream>

SplashAttack::SplashAttack(int dmg, int cost, int rng) : damage(dmg), energy_cost(cost), radius(rng < 1 ? 1 : rng) {}

void SplashAttack::upgrade() {
    radius += 1;
}

bool SplashAttack::use(Robot& user, Field& field, Position target) {
    if (user.get_energy() < energy_cost) return false;
    Position center = user.get_position();
    bool hit_someone = false;
    for (int i = -radius; i <= radius; i++) {
        for (int j = -radius; j <= radius; j++) {
            if (i == 0 && j == 0) continue;
            Position t(center.x + i, center.y + j);
            if (field.is_inside(t)) {
                Robot* other = field.get_robot_at(t);
                if (other != nullptr) {
                    other->change_health(-damage);
                    other->add_status(new Overload());
                    hit_someone = true;
                }
            }
        }
    }
    if (hit_someone) {
        user.change_energy(-energy_cost);
        return true;
    }
    return false;
}

const char* SplashAttack::get_name() const {
    return "Splash Attack";
}

bool SplashAttack::needs_target() const {
    return false;
}

int SplashAttack::get_range() const {
    return radius;
}

AbilityType SplashAttack::get_type() const {
    return AbilityType::SplashAttack;
}

int SplashAttack::get_damage() const {
    return damage;
}

int SplashAttack::get_energy_cost() const {
    return energy_cost;
}

int SplashAttack::get_radius() const {
    return radius;
}

void SplashAttack::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << damage << ' ' << energy_cost << ' ' << radius << '\n';
}
