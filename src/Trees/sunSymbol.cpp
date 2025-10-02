#include "Trees/sunSymbol.h"
#include "godot_cpp/variant/dictionary.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/vector3.hpp"

using namespace godot;

Ref<SunSymbol> SunSymbol::sym_start;
Ref<SunSymbol> SunSymbol::sym_forward;
Ref<SunSymbol> SunSymbol::sym_forward_Stunt;
Ref<SunSymbol> SunSymbol::sym_branch;
Ref<SunSymbol> SunSymbol::sym_endbranch;
Ref<SunSymbol> SunSymbol::sym_rotate;
Ref<SunSymbol> SunSymbol::sym_rotateleft;
Ref<SunSymbol> SunSymbol::sym_scale;
Ref<SunSymbol> SunSymbol::sym_leaf;
Ref<SunSymbol> SunSymbol::sym_pitchup;
Ref<SunSymbol> SunSymbol::sym_pitchdown;
Ref<SunSymbol> SunSymbol::sym_rollright;
Ref<SunSymbol> SunSymbol::sym_rollleft;
void SunSymbol::_bind_methods() {}

// // Tried to Bind inherited methods from Symbol and from SunSymbol

static void initialize_rules(Dictionary sym_map, Ref<NextSymbol> next_sym, String rules) {
	for (int i = 0; i < rules.length(); i++) {
		String char_str = rules.substr(i, 1);
		if (sym_map.has(char_str)) {
			// Use pointer to original symbol - state will be managed separately
			next_sym->symbols.push_back(sym_map[char_str]);
		}
	}
}

Ref<Symbol> SunSymbol::create_new_instance() {
	Ref<SunSymbol> new_sym = Ref<SunSymbol>(memnew(SunSymbol(this->sunDir, this->sunChange)));
	new_sym->set_name(this->get_name());
	new_sym->set_rules(this->get_rules());
	new_sym->current_direction = this->current_direction;
	new_sym->current_position = this->current_position;
	new_sym->depth = this->depth;
	return new_sym;
}

void SunSymbol::initialize_default_symbols() {
    // Call the overloaded version with default sun direction
    initialize_default_symbols(Vector3(0, 1, 0), Vector3(0,0,0)); // Default upward direction
}

void SunSymbol::initialize_default_symbols(Vector3 sun_dir, Vector3 sunChange) {
    // UtilityFunctions::print("SUN DIR IN INIT IS ", sun_dir);
    
	// // Create all symbols first with proper constructor
	// sym_start = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_forward = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_branch = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_endbranch = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_rotate = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_rotateleft = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_scale = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_leaf = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_pitchup = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_pitchdown = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_rollright = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));
	// sym_rollleft = Ref<SunSymbol>(memnew(SunSymbol(sun_dir)));

	sym_start.instantiate();
	sym_forward.instantiate();
    sym_forward_Stunt.instantiate();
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

	sym_start->sunDir = sun_dir;
	sym_forward->sunDir = sun_dir;
    sym_forward_Stunt->sunChange = sunChange;
	sym_branch->sunDir = sun_dir;
	sym_endbranch->sunDir = sun_dir;
	sym_rotate->sunDir = sun_dir;
	sym_rotateleft->sunDir = sun_dir;
	sym_scale->sunDir = sun_dir;
	sym_leaf->sunDir = sun_dir;
	sym_pitchup->sunDir = sun_dir;
	sym_pitchdown->sunDir = sun_dir;
	sym_rollright->sunDir = sun_dir;
	sym_rollleft->sunDir = sun_dir;

	sym_start->sunChange = sunChange;
	sym_forward->sunChange = sunChange;
	sym_forward_Stunt->sunChange = sunChange;
	sym_branch->sunChange = sunChange;
	sym_endbranch->sunChange = sunChange;
	sym_rotate->sunChange = sunChange;
	sym_rotateleft->sunChange = sunChange;
	sym_scale->sunChange = sunChange;
	sym_leaf->sunChange = sunChange;
	sym_pitchup->sunChange = sunChange;
	sym_pitchdown->sunChange = sunChange;
	sym_rollright->sunChange = sunChange;
	sym_rollleft->sunChange = sunChange;


	// Set names for all symbols
	sym_start->set_name("S");
	sym_forward->set_name("F");
	sym_forward_Stunt->set_name("Q");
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
	sym_map["Q"] = sym_forward_Stunt;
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
	initialize_rules(sym_map, start_next, "QF");

	start_rules[0] = start_next;
	sym_start->set_rules(start_rules);

	// F: Forward with drawing
	Dictionary forward_rules;
	Ref<NextSymbol> forward_next;

	forward_next.instantiate();

	forward_next->probability = 1;
	initialize_rules(sym_map, forward_next, "F*+[+F-F-FL]-[-F+F+FL]&[&F^F^FL]^[^F&F&FL]F");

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

SunSymbol::~SunSymbol() {}

Dictionary SunSymbol::clone(const Ref<Symbol> &dest) {
	Dictionary result;
	return result;
}

Symbols SunSymbol::apply_rules(Symbols syms) {
	Symbols newSyms;
    // UtilityFunctions::print("SUNDIR: ", sunDir);
	// Modified threshold to allow more branches
	double threshold = 0.3 + (0.7 / depth); // Lower threshold for more branches
	// double threshold = 0.5 + (0.5 / depth); // Original threshold
	// double threshold = 0.2 + (0.8 / depth); // Even more aggressive branching

	// Add maximum depth limit to prevent infinite recursion
	const int MAX_DEPTH = 8; // Allow deeper branching

	int branchDepth = 0;
	bool doingBranch = true;
	
	// Track current direction and position for this branch
	Vector3 current_dir = current_direction;
	Vector3 current_pos = current_position;
	const double rotation_angle = 15.0; // Reduced from 25 to 15 degrees for more controlled growth
	
	// Stack for saving branch state
	List<Vector3> direction_stack;
	List<Vector3> position_stack;
	

	for (int i = 0; i < syms.size(); i++) {
		Ref<SunSymbol> sym = ((Ref<SunSymbol>)syms[i])->create_new_instance();
        // UtilityFunctions::print("SUNCHANGE OF SYM BEFORE: ", sym->sunChange);
        
        // Track if we're starting a new branch
        bool is_starting_new_branch = true;
        
        // Check if this symbol will start a new branch (when branchDepth will increase from 0 to 1)
        Ref<SunSymbol> original_sym = Object::cast_to<SunSymbol>(syms[i].get_validated_object());
        if (original_sym.is_valid() && original_sym->get_name() == "[" && branchDepth == 0) {
            is_starting_new_branch = true;
        }
        
        // Only update sun direction for new branches
        if (is_starting_new_branch) {
            sym->sunDir = (sym->sunDir + sym->sunChange).normalized();
            // UtilityFunctions::print("Applying sun direction change to NEW branch: ", sym->sunDir);
        } else {
            // For existing branches, keep the original sun direction
            sym->sunDir = sunDir;
            // UtilityFunctions::print("Keeping original sun direction for existing branch: ", sym->sunDir);
        }
        
		// Apply sun direction influence to new branches
        if (is_starting_new_branch) {
            current_dir = current_dir.lerp(sunDir, .01).normalized();
            // UtilityFunctions::print("Applying sun influence to direction for NEW branch: ", current_dir);
        }
		
		// Apply rotations and movements based on symbol type
		if (sym->get_name() == "+") {
			// Rotate right around Z-axis (yaw)
			Basis rotation = Basis().rotated(Vector3(0, 0, 1), Math::deg_to_rad(rotation_angle));
			current_dir = rotation.xform(current_dir);
		} else if (sym->get_name() == "-") {
			// Rotate left around Z-axis (yaw)
			Basis rotation = Basis().rotated(Vector3(0, 0, 1), Math::deg_to_rad(-rotation_angle));
			current_dir = rotation.xform(current_dir);
		} else if (sym->get_name() == "&") {
			// Pitch up around X-axis
			Basis rotation = Basis().rotated(Vector3(1, 0, 0), Math::deg_to_rad(rotation_angle));
			current_dir = rotation.xform(current_dir);
		} else if (sym->get_name() == "^") {
			// Pitch down around X-axis
			Basis rotation = Basis().rotated(Vector3(1, 0, 0), Math::deg_to_rad(-rotation_angle));
			current_dir = rotation.xform(current_dir);
		} else if (sym->get_name() == "\\") {
			// Roll right around Y-axis
			Basis rotation = Basis().rotated(Vector3(0, 1, 0), Math::deg_to_rad(rotation_angle));
			current_dir = rotation.xform(current_dir);
		} else if (sym->get_name() == "/") {
			// Roll left around Y-axis
			Basis rotation = Basis().rotated(Vector3(0, 1, 0), Math::deg_to_rad(-rotation_angle));
			current_dir = rotation.xform(current_dir);
		} else if (sym->get_name() == "F") {
			// Move forward in current direction
			Vector3 new_pos = current_pos + current_dir;
			current_pos = new_pos;
		} else if (sym->get_name() == "[") {
			// Save current state to stack
			direction_stack.push_back(current_dir);
			position_stack.push_back(current_pos);
		} else if (sym->get_name() == "]") {
			// Restore state from stack
			if (!direction_stack.is_empty() && !position_stack.is_empty()) {
				current_dir = direction_stack.back()->get();
				current_pos = position_stack.back()->get();
				direction_stack.pop_back();
				position_stack.pop_back();
			}
		} else if (sym->get_name() == "S") {
			// Initialize start symbol with proper position (matching the sun tree transform)
			current_pos = Vector3(20, 0, 30); // Start at the expected position
			current_dir = Vector3(0, 1, 0); // Grow upward
		}
		
		// ALWAYS set the current direction and position on the symbol
		sym->set_current_direction(current_dir);
		sym->set_current_position(current_pos);
		
        if (sym->get_name() == "[") {
			if (branchDepth == 0) {
				// Only decide to create a new branch at the root level
				doingBranch = ((double)rand() / RAND_MAX) < threshold;
			}
			// Always add the [ symbol if we're doing this branch
			if (doingBranch) {
				newSyms.append(sym);
			}
			branchDepth++;
		} else if (sym->get_name() == "]") {
			// Always add the ] symbol if we're doing this branch
			if (doingBranch) {
				newSyms.append(sym);
			}
			branchDepth--;
		} else {
			// For all other symbols (F, +, -, etc.), add them if we're at root level OR if we're inside a branch that was decided to be created
			if (branchDepth == 0 || doingBranch) {
				newSyms.append(sym);
			}
		}

		// Set depth for all symbols
		if (branchDepth > 0) {
			sym->depth = depth + 1;
		} else {
			sym->depth = depth;
		}
	}

    
	// print_line("New symbols generated: ", newSyms.size());
	for (int i = 0; i < newSyms.size(); i++) {
		Ref<SunSymbol> sym = newSyms[i];
		if (sym.is_valid()) {
			// print_line("Symbol ", i, ": ", sym->get_name(), " - ", sym->get_direction_string());
		}
	}

	return newSyms;
}

String SunSymbol::to_string() { return name; }

String SunSymbol::get_direction_string() const {
	return String("Direction: (") + String::num(current_direction.x, 3) + ", " + String::num(current_direction.y, 3) + ", " + String::num(current_direction.z, 3) + ") - Position: (" + String::num(current_position.x, 3) + ", " + String::num(current_position.y, 3) + ", " + String::num(current_position.z, 3) + ")";
}

float SunSymbol::get_angle_from_up() const {
	Vector3 up_vector = Vector3(0, 1, 0);
	float angle = current_direction.angle_to(up_vector);
	return Math::rad_to_deg(angle);
}
