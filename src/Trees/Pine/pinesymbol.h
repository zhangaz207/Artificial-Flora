#ifndef PINE_SYMBOL
#define PINE_SYMBOL

#include "../../symbol.h"

namespace godot {

// class PineSymbol: public Resource { // inherit from resource
//     GDCLASS(PineSymbol, Resource);

// public:
//     static Ref<PineSymbol> sym_start;

//     PineSymbol() : Symbol() {}
//     PineSymbol(String sym, Dictionary nextSym);
//     ~PineSymbol();

//     static void initialize_default_symbols();

// protected:
// 	static void _bind_methods();

// };

class PineSymbol : public Symbol {
public:
	using NextSymbolMap = Dictionary;
	static Ref<PineSymbol> sym_start;
	static Ref<PineSymbol> sym_forward; // F: Forward with drawing
	static Ref<PineSymbol> sym_branch; // [: Start branch
	static Ref<PineSymbol> sym_endbranch; // ]: End branch
	static Ref<PineSymbol> sym_rotate; // +: Rotate right
	static Ref<PineSymbol> sym_rotateleft; // -: Rotate left
	static Ref<PineSymbol> sym_scale; // *: Scale width
	static Ref<PineSymbol> sym_leaf; // L: Draw leaf
	static Ref<PineSymbol> sym_pitchup; // &: Pitch up
	static Ref<PineSymbol> sym_pitchdown; // ^: Pitch down
	static Ref<PineSymbol> sym_rollright; // \: Roll right
	static Ref<PineSymbol> sym_rollleft; // /: Roll left
	// static Ref<Symbol> sym_right;
	int depth = 0;

protected:
	// String name;
	// NextSymbolMap nextSyms;
	static void _bind_methods();

public:
	// Add default constructor
	PineSymbol() : Symbol() {}
	PineSymbol(String sym, Dictionary nextSym) : Symbol() {
		set_name(sym);
		set_rules(nextSym);
	}
	~PineSymbol() override;

	void set_name(const String &p_name) override { name = p_name; }
	String get_name() const override { return name; }

	NextSymbolMap get_rules() const override { return nextSyms; }

	Dictionary clone(const Ref<Symbol> &dest) override;
	// Symbol::Symbols get_next_syms() override;
	Symbols apply_rules(Symbols syms) override;

	String to_string() override;

	void initialize_default_symbols() override;

	// Properly declare set_rules
	void set_rules(const Dictionary &rules) override { nextSyms = rules; }
};

// Add type information for SymbolF
template <> struct GetTypeInfo<Ref<Symbol>> {
	static constexpr Variant::Type VARIANT_TYPE = Variant::Type::OBJECT;
	static constexpr GDExtensionVariantType VARIANT_TYPE_GDEXTENSION =
			GDExtensionVariantType::GDEXTENSION_VARIANT_TYPE_OBJECT;
	static constexpr GDExtensionClassMethodArgumentMetadata METADATA =
			GDExtensionClassMethodArgumentMetadata::GDEXTENSION_METHOD_ARGUMENT_METADATA_NONE;
	static inline const char *get_class_name() { return "Symbol"; }
	static inline const GDExtensionClassLibraryPtr get_class_library() { return internal::library; }
	static inline PropertyInfo get_class_info() {
		PropertyInfo info;
		info.type = VARIANT_TYPE;
		info.class_name = get_class_name();
		return info;
	}
};

// Add PtrToArg specialization for Symbol
template <> struct PtrToArg<Ref<Symbol>> {
	static inline Ref<Symbol> convert(const void *p_ptr) { return *static_cast<const Ref<Symbol> *>(p_ptr); }
	static inline void encode(Ref<Symbol> p_val, const void *p_ptr) {
		*static_cast<Ref<Symbol> *>(const_cast<void *>(p_ptr)) = p_val;
	}
};

// Add VariantCaster specialization for Symbol
template <> struct VariantCaster<Ref<Symbol>> {
	static inline Ref<Symbol> cast(const Variant &p_variant) {
		return Ref<Symbol>(Object::cast_to<Symbol>(p_variant.get_validated_object()));
	}
};

} //namespace godot

#endif // PINE_SYMBOL

// namespace godot {

// class PineSymbol: public Resource { // inherit from resource
//     GDCLASS(PineSymbol, Resource);

// public:
//     static Ref<PineSymbol> sym_start;

//     PineSymbol() : Symbol() {}
//     PineSymbol(String sym, Dictionary nextSym);
//     ~PineSymbol();

//     static void initialize_default_symbols();

// protected:
// 	static void _bind_methods();

// };

// }
