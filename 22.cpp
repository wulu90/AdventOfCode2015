#include <map>
#include <print>
#include <queue>
#include <set>

using namespace std;

enum class turn { player, boss };

struct spell {
    enum type { magic_missile, drain, shield, poison, recharge };

    int cost;
    int damage;
    int hit_add;
    int armor_increase;
    int mana_add;
    int effect_last;
};

vector<spell::type> select_spell(int curr_mana, const map<spell::type, spell>& spell_map, const map<spell::type, int>& spell_active) {
    vector<spell::type> opt_spells;
    for (auto& [st, sp] : spell_map) {
        if (sp.cost <= curr_mana && (!spell_active.contains(st) || (spell_active.contains(st) && spell_active.at(st) == 0))) {
            opt_spells.push_back(st);
        }
    }
    return opt_spells;
}

void part1() {
    const int boss_hit_points   = 51;
    const int boss_damage       = 9;
    const int player_hit_points = 50;
    const int mana              = 500;

    const map<spell::type, spell> spell_map{{spell::magic_missile, {53, 4, 0, 0, 0, 0}},
                                            {spell::drain, {73, 2, 2, 0, 0, 0}},
                                            {spell::shield, {113, 0, 0, 7, 0, 6}},
                                            {spell::poison, {173, 3, 0, 0, 0, 6}},
                                            {spell::recharge, {229, 0, 0, 0, 101, 5}}};

    using node = tuple<int, int, turn, int, int, map<spell::type, int>>;    // cost_mana,remian,player/boss,player_hit,boss_hit,spell_active
    priority_queue<node, vector<node>, greater<node>> pq;
    set<node> visited;
    pq.push({0, mana, turn::player, player_hit_points, boss_hit_points, {}});

    while (!pq.empty()) {
        node curr = pq.top();
        pq.pop();

        if (visited.contains(curr)) {
            continue;
        }

        auto [curr_cost, curr_mana, curr_turn, curr_p, curr_b, curr_ac] = curr;

        if (curr_p <= 0) {
            continue;
        }

        if (curr_b <= 0) {
            println("{}", curr_cost);
            break;
        }

        int effect_damage = curr_ac.contains(spell::poison) ? spell_map.at(spell::poison).damage : 0;
        int mana_next     = curr_mana + (curr_ac.contains(spell::recharge) ? spell_map.at(spell::recharge).mana_add : 0);
        int player_armor  = curr_ac.contains(spell::shield) ? spell_map.at(spell::shield).armor_increase : 0;

        map<spell::type, int> next_ac;
        for (auto& [st, t] : curr_ac) {
            if (t != 0) {
                next_ac.insert({st, t - 1});
            }
        }

        if (curr_turn == turn::player) {
            auto opts = select_spell(mana_next, spell_map, next_ac);

            if (opts.empty()) {
                continue;
            }

            for (auto& st : opts) {
                int damage  = 0;
                auto tmp_ac = next_ac;
                auto& sp    = spell_map.at(st);

                switch (st) {
                case spell::magic_missile:
                case spell::drain:
                    damage = effect_damage + sp.damage;
                    break;
                case spell::shield:
                case spell::poison:
                case spell::recharge:
                    tmp_ac.insert({st, sp.effect_last});
                    break;
                }

                pq.push({curr_cost + sp.cost, mana_next - sp.cost, turn::boss, curr_p + sp.hit_add, curr_b - damage, tmp_ac});
            }
        } else {
            int damage = max(boss_damage - player_armor, 1);
            pq.push({curr_cost, mana_next, turn::player, curr_p - damage, curr_b - effect_damage, next_ac});
        }

        visited.insert(curr);
    }
}

int main() {
    part1();
    return 0;
}
