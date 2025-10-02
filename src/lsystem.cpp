#include "lsystem.h"
#include "godot_cpp/variant/variant.hpp"

using namespace godot;

void LSystem::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_axiom", "axiom"), &LSystem::set_axiom);
	ClassDB::bind_method(D_METHOD("get_axiom"), &LSystem::get_axiom);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "axiom"), "set_axiom", "get_axiom");

	ClassDB::bind_method(D_METHOD("set_rules", "rules"), &LSystem::set_rules);
	ClassDB::bind_method(D_METHOD("get_rules"), &LSystem::get_rules);
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "rules"), "set_rules", "get_rules");

	ClassDB::bind_method(D_METHOD("set_sun", "Sun Direction"), &LSystem::set_sun);
	ClassDB::bind_method(D_METHOD("get_sun"), &LSystem::get_sun);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3  , "sunDir"), "set_sun", "get_sun");

    ClassDB::bind_method(D_METHOD("set_sun_change", "sun_change"), &LSystem::set_sun_change);
	ClassDB::bind_method(D_METHOD("get_sun_change"), &LSystem::get_sun_change);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "sun_change"), "set_sun_change", "get_sun_change");

}

void LSystem::set_axiom(const String &p_axiom) { axiom = p_axiom; }

String LSystem::get_axiom() const { return axiom; }

void LSystem::set_rules(const Dictionary &p_rules) { rules = p_rules; }

Dictionary LSystem::get_rules() const { return rules; }

void LSystem::set_sun(const Vector3 &p_sun) { sunDir = p_sun.normalized(); }

Vector3 LSystem::get_sun() const { return sunDir; }

void LSystem::set_sun_change(const Vector3 &p_sun) { sunChange = p_sun; }

Vector3 LSystem::get_sun_change() const { return sunChange; }
// // Explicit specialization for SunSymbol
// template <>
// Ref<godot::SunSymbol> LSystem::make_symbol<godot::SunSymbol>(const Vector3 &sunDir) {
// 	return Ref<godot::SunSymbol>(memnew(godot::SunSymbol(sunDir)));
// }
