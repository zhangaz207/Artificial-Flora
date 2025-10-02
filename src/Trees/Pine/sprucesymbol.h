#ifndef SPRUCE_SYMBOL
#define SPRUCE_SYMBOL

#include "../../symbol.h"

namespace godot {

class SpruceSymbol : public Symbol {
public:
    using NextSymbolMap = Dictionary;
    static Ref<SpruceSymbol> sym_start;
    static Ref<SpruceSymbol> sym_forward; // F: Forward with drawing
    static Ref<SpruceSymbol> sym_branch; // [: Start branch
    static Ref<SpruceSymbol> sym_endbranch; // ]: End branch
    static Ref<SpruceSymbol> sym_rotate; // +: Rotate right
    static Ref<SpruceSymbol> sym_rotateleft; // -: Rotate left
    static Ref<SpruceSymbol> sym_scale; // *: Scale width
    static Ref<SpruceSymbol> sym_leaf; // L: Draw leaf
    static Ref<SpruceSymbol> sym_pitchup; // &: Pitch up
    static Ref<SpruceSymbol> sym_pitchdown; // ^: Pitch down
    static Ref<SpruceSymbol> sym_rollright; // \: Roll right
    static Ref<SpruceSymbol> sym_rollleft; // /: Roll left
    int depth = 0;

protected:
    static void _bind_methods();

public:
    SpruceSymbol() : Symbol() {}
    SpruceSymbol(String sym, Dictionary nextSym) : Symbol() {
        set_name(sym);
        set_rules(nextSym);
    }
    ~SpruceSymbol() override;

    void set_name(const String &p_name) override { name = p_name; }
    String get_name() const override { return name; }

    NextSymbolMap get_rules() const override { return nextSyms; }

    Dictionary clone(const Ref<Symbol> &dest) override;
    Symbols apply_rules(Symbols syms) override;

    String to_string() override;

    void initialize_default_symbols() override;

    void set_rules(const Dictionary &rules) override { nextSyms = rules; }
};

} //namespace godot

#endif // SPRUCE_SYMBOL
