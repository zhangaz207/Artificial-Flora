#ifndef SYMBOL_H
#define SYMBOL_H

#include "godot_cpp/classes/resource.hpp"
#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/geometry_instance3d.hpp>
#include <godot_cpp/classes/immediate_mesh.hpp>
#include <godot_cpp/classes/mesh.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/classes/time.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/core/binder_common.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/core/type_info.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace godot {

// Forward declaration
class Symbol;

using Symbols = TypedArray<Symbol>;

// State management for symbols
struct SymbolState {
	Vector3 direction;
	Vector3 position;
	int depth;
	
	SymbolState() : direction(Vector3(0, 1, 0)), position(Vector3(0, 0, 0)), depth(0) {}
	SymbolState(Vector3 dir, Vector3 pos, int d) : direction(dir), position(pos), depth(d) {}
};

class NextSymbol : public Resource {
	GDCLASS(NextSymbol, Resource);

public:
	int probability;
	Symbols symbols;

	NextSymbol() : probability(0) {}

	void set_probability(int p_probability) { probability = p_probability; }
	int get_probability() const { return probability; }

	void set_symbols(const Symbols &p_symbols) { symbols = p_symbols; }
	Symbols get_symbols() const { return symbols; }

protected:
	static void _bind_methods() {
		ClassDB::bind_method(D_METHOD("set_probability", "probability"), &NextSymbol::set_probability);
		ClassDB::bind_method(D_METHOD("get_probability"), &NextSymbol::get_probability);
		ADD_PROPERTY(PropertyInfo(Variant::INT, "probability"), "set_probability", "get_probability");

		ClassDB::bind_method(D_METHOD("set_symbols", "symbols"), &NextSymbol::set_symbols);
		ClassDB::bind_method(D_METHOD("get_symbols"), &NextSymbol::get_symbols);
		ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "symbols"), "set_symbols", "get_symbols");
	}
};

class Symbol : public Resource {
public:
	using Symbols = TypedArray<Symbol>;
	using NextSymbolMap = Dictionary;
	static Ref<Symbol> sym_start;

protected:
	String name;
	NextSymbolMap nextSyms;

public:
	Symbol() : name("") {}
	virtual ~Symbol() = default;

	virtual void set_name(const String &p_name) { name = p_name; }
	virtual String get_name() const { return name; }

	virtual NextSymbolMap get_rules() const { return nextSyms; }
	virtual void set_rules(const Dictionary &rules) { nextSyms = rules; }

	virtual Dictionary clone(const Ref<Symbol> &dest) = 0;
	virtual String to_string() = 0;

	// virtual Symbols get_next_syms() = 0;
	Symbols get_next_syms() {
		if (nextSyms.size() == 0) {
			Symbol::Symbols result;
			// Return the original symbol (pointer) - state will be managed separately
            result.push_back(this);
			return result;
		}
		Array keys = nextSyms.keys();
		int prob_sum = 0;
		for (int i = 0; i < keys.size(); i++) {
			Ref<NextSymbol> next_sym = nextSyms[keys[i]];
			prob_sum += next_sym->probability;
		}

		double random = ((double)rand() / RAND_MAX) * prob_sum;
		int curr_prob = 0;
		for (int i = 0; i < keys.size(); i++) {
			Ref<NextSymbol> next_sym = nextSyms[keys[i]];
			curr_prob += next_sym->probability;
			if (random <= curr_prob) {
                // UtilityFunctions::print("LOTS OF F: ", this->name);
				return apply_rules(next_sym->symbols);
			}
		}
		// UtilityFunctions::print("Error: No valid symbol found in probability distribution");
		// UtilityFunctions::print("Random value: ", random);
		// UtilityFunctions::print("Total probability: ", prob_sum);
		// UtilityFunctions::print("Number of keys: ", keys.size());
		for (int i = 0; i < keys.size(); i++) {
			Ref<NextSymbol> next_sym = nextSyms[keys[i]];
			// UtilityFunctions::print("Key ", i, ": probability = ", next_sym->probability);
		}
		Symbol::Symbols result;
		return result;
	}

	virtual Symbols apply_rules(Symbols syms) = 0;

	virtual void initialize_default_symbols() = 0;
};

} //namespace godot

#endif // symbol_h
