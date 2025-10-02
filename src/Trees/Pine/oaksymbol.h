#ifndef OAK_SYMBOL
#define OAK_SYMBOL

#include "../../symbol.h"

namespace godot {

class OakSymbol : public Symbol {
public:
    using NextSymbolMap = Dictionary;
    static Ref<OakSymbol> sym_start;
    static Ref<OakSymbol> sym_forward; // F: Forward with drawing
    static Ref<OakSymbol> sym_branch; // [: Start branch
    static Ref<OakSymbol> sym_endbranch; // ]: End branch
    static Ref<OakSymbol> sym_rotate; // +: Rotate right
    static Ref<OakSymbol> sym_rotateleft; // -: Rotate left
    static Ref<OakSymbol> sym_scale; // *: Scale width
    static Ref<OakSymbol> sym_leaf; // L: Draw leaf
    static Ref<OakSymbol> sym_pitchup; // &: Pitch up
    static Ref<OakSymbol> sym_pitchdown; // ^: Pitch down
    static Ref<OakSymbol> sym_rollright; // \: Roll right
    static Ref<OakSymbol> sym_rollleft; // /: Roll left
    static Ref<OakSymbol> sym_apple; // A: Draw apple
    int depth = 0;

protected:
    static void _bind_methods();

public:
    OakSymbol() : Symbol() {}
    OakSymbol(String sym, Dictionary nextSym) : Symbol() {
        set_name(sym);
        set_rules(nextSym);
    }
    ~OakSymbol() override;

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

#endif // OAK_SYMBOL 
