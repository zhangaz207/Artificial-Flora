#include "Trees/Pine/willowsymbol.h"
#include "godot_cpp/variant/dictionary.hpp"
#include "godot_cpp/variant/utility_functions.hpp"

using namespace godot;

Ref<WillowSymbol> WillowSymbol::sym_start;
Ref<WillowSymbol> WillowSymbol::sym_forward;
Ref<WillowSymbol> WillowSymbol::sym_branch;
Ref<WillowSymbol> WillowSymbol::sym_endbranch;
Ref<WillowSymbol> WillowSymbol::sym_rotate;
Ref<WillowSymbol> WillowSymbol::sym_rotateleft;
Ref<WillowSymbol> WillowSymbol::sym_scale;
Ref<WillowSymbol> WillowSymbol::sym_leaf;
Ref<WillowSymbol> WillowSymbol::sym_pitchup;
Ref<WillowSymbol> WillowSymbol::sym_pitchdown;
Ref<WillowSymbol> WillowSymbol::sym_rollright;
Ref<WillowSymbol> WillowSymbol::sym_rollleft;

void WillowSymbol::_bind_methods() {}

static void initialize_rules(Dictionary sym_map, Ref<NextSymbol> next_sym, String rules) {
    for (int i = 0; i < rules.length(); i++) {
        next_sym->symbols.push_back(sym_map[rules.substr(i, 1)]);
    }
}

void WillowSymbol::initialize_default_symbols() {
    // Create all symbols first
    sym_start.instantiate();
    sym_forward.instantiate();
    sym_branch.instantiate();
    sym_endbranch.instantiate();
    sym_rotate.instantiate();
    sym_rotateleft.instantiate();
    sym_scale.instantiate();
    sym_leaf.instantiate();
    sym_pitchup.instantiate();
    sym_pitchdown.instantiate();
    sym_rollright.instantiate();
    sym_rollleft.instantiate();

    // Set names for all symbols
    sym_start->set_name("S");
    sym_forward->set_name("F");
    sym_branch->set_name("[");
    sym_endbranch->set_name("]");
    sym_rotate->set_name("+");
    sym_rotateleft->set_name("-");
    sym_scale->set_name("*");
    sym_leaf->set_name("L");
    sym_pitchup->set_name("&");
    sym_pitchdown->set_name("^");
    sym_rollright->set_name("\\");
    sym_rollleft->set_name("/");

    Dictionary no_rules;

    Dictionary sym_map;
    sym_map[sym_start->get_name()] = sym_start;
    sym_map[sym_forward->get_name()] = sym_forward;
    sym_map[sym_branch->get_name()] = sym_branch;
    sym_map[sym_endbranch->get_name()] = sym_endbranch;
    sym_map[sym_rotate->get_name()] = sym_rotate;
    sym_map[sym_rotateleft->get_name()] = sym_rotateleft;
    sym_map[sym_scale->get_name()] = sym_scale;
    sym_map[sym_leaf->get_name()] = sym_leaf;
    sym_map[sym_pitchup->get_name()] = sym_pitchup;
    sym_map[sym_pitchdown->get_name()] = sym_pitchdown;
    sym_map[sym_rollright->get_name()] = sym_rollright;
    sym_map[sym_rollleft->get_name()] = sym_rollleft;

    // Set up rules for each symbol
    Dictionary start_rules;
    Ref<NextSymbol> start_next;
    start_next.instantiate();
    start_next->probability = 1;
    start_next->symbols.push_back(sym_forward);

    start_rules[0] = start_next;
    sym_start->set_rules(start_rules);

    // F: Forward with drawing - Modified for willow-like growth pattern
    Dictionary forward_rules;
    Ref<NextSymbol> forward_next;
    forward_next.instantiate();
    forward_next->probability = 1;
    // Add L at the end of each branch for leaves
    initialize_rules(sym_map, forward_next, "FF*^[^F&F&FL]&[&F^F^FL]-[-F+F+FL]+[+F-F-FL]");

    forward_rules[0] = forward_next;
    sym_forward->set_rules(forward_rules);

    // Set up rules for other symbols
    sym_branch->set_rules(no_rules);
    sym_endbranch->set_rules(no_rules);
    sym_rotate->set_rules(no_rules);
    sym_rotateleft->set_rules(no_rules);
    sym_scale->set_rules(no_rules);
    sym_leaf->set_rules(no_rules);
    sym_pitchup->set_rules(no_rules);
    sym_pitchdown->set_rules(no_rules);
    sym_rollright->set_rules(no_rules);
    sym_rollleft->set_rules(no_rules);
}

WillowSymbol::~WillowSymbol() {}

Dictionary WillowSymbol::clone(const Ref<Symbol> &dest) {
    Dictionary result;
    return result;
}

Symbols WillowSymbol::apply_rules(Symbols syms) {
    Symbols newSyms;

    // Modified threshold for willow-like branching pattern
    double threshold = 0.6 + (0.2 / depth); // Slightly lower threshold for thinner branches

    int branchDepth = 0;
    bool doingBranch = true;
    for (int i = 0; i < syms.size(); i++) {
        Ref<WillowSymbol> sym = syms[i];
        if (sym->get_name() == "[") {
            if (branchDepth == 0) {
                doingBranch = ((double)rand() / RAND_MAX) < threshold;
            }
            if (doingBranch) {
                newSyms.append(sym);
            }
            branchDepth++;
        } else if (sym->get_name() == "]") {
            if (doingBranch) {
                newSyms.append(sym);
            }
            branchDepth--;
        } else if (branchDepth == 0 || doingBranch) {
            sym->depth = depth;
            newSyms.append(sym);
        }

        if (branchDepth > 0) {
            sym->depth = depth + 1;
        } else {
            sym->depth = depth;
        }
    }

    return newSyms;
}

String WillowSymbol::to_string() { return name; } 
