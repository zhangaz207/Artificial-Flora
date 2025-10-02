#ifndef SUN_SYMBOL
#define SUN_SYMBOL

#include "../symbol.h"
#include "godot_cpp/variant/vector3.hpp"

namespace godot {

class SunSymbol : public Symbol {
public:
	using NextSymbolMap = Dictionary;
	static Ref<SunSymbol> sym_start;
	static Ref<SunSymbol> sym_forward; // F: Forward with drawing
	static Ref<SunSymbol> sym_forward_Stunt;
	static Ref<SunSymbol> sym_branch; // [: Start branch
	static Ref<SunSymbol> sym_endbranch; // ]: End branch
	static Ref<SunSymbol> sym_rotate; // +: Rotate right
	static Ref<SunSymbol> sym_rotateleft; // -: Rotate left
	static Ref<SunSymbol> sym_scale; // *: Scale width
	static Ref<SunSymbol> sym_leaf; // L: Draw leaf
	static Ref<SunSymbol> sym_pitchup; // &: Pitch up
	static Ref<SunSymbol> sym_pitchdown; // ^: Pitch down
	static Ref<SunSymbol> sym_rollright; // \: Roll right
	static Ref<SunSymbol> sym_rollleft; // /: Roll left
	int depth = 0;
    Vector3 sunDir;
    Vector3 sunChange;
    
    // Direction tracking properties for F branches
    Vector3 current_direction = Vector3(0, 1, 0); // Default upward direction
    Vector3 current_position = Vector3(0, 0, 0);  // Current position in 3D space

protected:
	static void _bind_methods();

public:
	// Add default constructor
	SunSymbol(const Vector3& dir = Vector3(),const Vector3& dir2 = Vector3() ) : Symbol(), sunDir(dir), sunChange(dir2) {
		// Initialize direction tracking with sun direction if provided
		if (dir != Vector3()) {
			current_direction = dir.normalized();
		}
	}
	SunSymbol(String sym, Dictionary nextSym) : Symbol() {
		set_name(sym);
		set_rules(nextSym);
	}
	~SunSymbol() override;

	// void set_name(const String &p_name) override { name = p_name; }
	// String get_name() const override { return name; }

    Ref<Symbol> create_new_instance();

	Dictionary clone(const Ref<Symbol> &dest) override;
	// Symbol::Symbols get_next_syms() override;
	Symbols apply_rules(Symbols syms) override;

	String to_string() override;

	void initialize_default_symbols() override;

	// Overloaded version that takes sun direction
	void initialize_default_symbols(Vector3 sun_dir, Vector3 sunChange);

	// Properly declare set_rules
	// NextSymbolMap get_rules() const override { return nextSyms; }
	// void set_rules(const Dictionary &rules) override { nextSyms = rules; }
	
	// Direction getter methods
	Vector3 get_current_direction() const { return current_direction; }
	Vector3 get_current_position() const { return current_position; }
	
	// Direction setter methods
	void set_current_direction(const Vector3& dir) { current_direction = dir; }
	void set_current_position(const Vector3& pos) { current_position = pos; }
	
	// Utility method to get formatted direction string
	String get_direction_string() const;
	
	// Method to calculate angle from current direction
	float get_angle_from_up() const;
};

} //namespace godot

#endif // SUN_SYMBOL
