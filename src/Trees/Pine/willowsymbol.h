#ifndef WILLOW_SYMBOL
#define WILLOW_SYMBOL

#include "../../symbol.h"

namespace godot {

class WillowSymbol : public Symbol {
public:
    using NextSymbolMap = Dictionary;
    static Ref<WillowSymbol> sym_start;
    static Ref<WillowSymbol> sym_forward; // F: Forward with drawing
    static Ref<WillowSymbol> sym_branch; // [: Start branch
    static Ref<WillowSymbol> sym_endbranch; // ]: End branch
    static Ref<WillowSymbol> sym_rotate; // +: Rotate right
    static Ref<WillowSymbol> sym_rotateleft; // -: Rotate left
    static Ref<WillowSymbol> sym_scale; // *: Scale width
    static Ref<WillowSymbol> sym_leaf; // L: Draw leaf
    static Ref<WillowSymbol> sym_pitchup; // &: Pitch up
    static Ref<WillowSymbol> sym_pitchdown; // ^: Pitch down
    static Ref<WillowSymbol> sym_rollright; // \: Roll right
    static Ref<WillowSymbol> sym_rollleft; // /: Roll left
    int depth = 0;

protected:
    static void _bind_methods();

public:
    WillowSymbol() : Symbol() {}
    WillowSymbol(String sym, Dictionary nextSym) : Symbol() {
        set_name(sym);
        set_rules(nextSym);
    }
    ~WillowSymbol() override;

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

#endif // WILLOW_SYMBOL 
