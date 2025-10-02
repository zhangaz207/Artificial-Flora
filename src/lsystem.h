#ifndef LSYSTEM_H
#define LSYSTEM_H

#include "godot_cpp/core/print_string.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "symbol.h"
#include "Trees/sunSymbol.h"
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class LSystem : public Resource {
	GDCLASS(LSystem, Resource);

private:
	String axiom;
	Dictionary rules;
    Vector3 sunDir;
    Vector3 sunChange;

    // Helper to get type name as string
    template <typename T>
    static String get_type_name() {
        return String(typeid(T).name());
    }

    // Alternative: Get cleaner type names
    template <typename T>
    static String get_clean_type_name() {
        return "Unknown";
    }
    
    template <>
    static String get_clean_type_name<SunSymbol>() {
        return "SunSymbol";
    }
    
    // Add more specializations for other symbol types as needed

    // Helper for correct symbol construction
    template <typename T>
    static Ref<T> make_symbol(const Vector3 &sunDir, const Vector3 &sunChange) {
        // UtilityFunctions::print("make_symbol function entered for type: ", get_clean_type_name<T>());
        
        // Print the type name for debugging
        // UtilityFunctions::print("Creating symbol of type: ", get_type_name<T>());
        
        // Check if T is SunSymbol at compile time
        if constexpr (std::is_same_v<T, SunSymbol>) {
            // // UtilityFunctions::print("Using SunSymbol constructor with sunDir: ", sunDir);
            // Use SunSymbol constructor that takes sunDir
            return Ref<T>(memnew(T(sunDir, sunChange)));
        } else {
            // UtilityFunctions::print("Using default constructor");
            // Use default constructor for other symbol types
            return Ref<T>(memnew(T()));
        }
    }

protected:
	static void _bind_methods();

public:


	void set_axiom(const String &p_axiom);
	String get_axiom() const;

	void set_rules(const Dictionary &p_rules);
	Dictionary get_rules() const;

	void set_sun(const Vector3 &p_sun);
	Vector3 get_sun() const;

	void set_sun_change(const Vector3 &p_sun);
	Vector3 get_sun_change() const;

	template <typename T> Symbol::Symbols generate(int64_t iterations) const {
		static_assert(std::is_base_of<Symbol, T>::value, "T must be derived from Symbol");

		// UtilityFunctions::print("=== LSystem::generate called for type: ", get_clean_type_name<T>(), " with iterations: ", iterations);

		// Create an instance of T to call initialize_default_symbols
        // UtilityFunctions::print("About to call make_symbol for type: ", get_clean_type_name<T>());
        Ref<T> instance = make_symbol<T>(sunDir, sunChange);
        // UtilityFunctions::print("make_symbol completed, about to call initialize_default_symbols");
        if constexpr (std::is_same_v<T, SunSymbol>) {
            instance->initialize_default_symbols(sunDir, sunChange);
        } else {
            instance->initialize_default_symbols();
        }
		typename T::Symbols result;
		
		// Use the resource axiom if available, otherwise use sym_start
		if (axiom.length() > 0 && axiom == "S" && T::sym_forward.is_valid()) {
			// Create a new instance of the forward symbol for the axiom
			Ref<T> new_forward;
			new_forward.instantiate();
			new_forward->set_name(T::sym_forward->get_name());
			new_forward->set_rules(T::sym_forward->get_rules());
			result.push_back(new_forward);
		} else {
			result.push_back(T::sym_start);
		}

		for (int64_t i = 0; i < iterations; i++) {
			typename T::Symbols next_result;

            

			for (int64_t j = 0; j < result.size(); j++) {
				Variant sym_variant = result[j];
				T *sym = Object::cast_to<T>(sym_variant.get_validated_object());
				if (sym) {

					typename T::Symbols syms = sym->get_next_syms();
					for (int64_t k = 0; k < syms.size(); k++) {
						next_result.push_back(syms[k]);
					}
				}
			}
			result = next_result;

            String result_s;
            for (int64_t i = 0; i < result.size(); i++) {
                Variant sym_variant = result[i];
                T *sym = Object::cast_to<T>(sym_variant.get_validated_object());
                if (sym) {
                    result_s += sym->to_string();
                }
            }

            // UtilityFunctions::print("(", i + 1,")result_s: ", result_s);

		}

		String result_s;
		for (int64_t i = 0; i < result.size(); i++) {
			Variant sym_variant = result[i];
			T *sym = Object::cast_to<T>(sym_variant.get_validated_object());
			if (sym) {
				result_s += sym->to_string();
			}
		}

        // UtilityFunctions::print("(FINAL)result_s: ", result_s);

		return result;
	}
};

} // namespace godot

#endif // LSYSTEM_H
