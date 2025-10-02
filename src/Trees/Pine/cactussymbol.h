#ifndef CACTUS_SYMBOL
#define CACTUS_SYMBOL

#include "../../symbol.h"

namespace godot {

class CactusSymbol : public Symbol {
public:
    using NextSymbolMap = Dictionary;
    static Ref<CactusSymbol> sym_start;
    static Ref<CactusSymbol> sym_forward; // F: Forward with drawing
    static Ref<CactusSymbol> sym_branch; // [: Start branch
    static Ref<CactusSymbol> sym_endbranch; // ]: End branch
    static Ref<CactusSymbol> sym_rotate; // +: Rotate right
    static Ref<CactusSymbol> sym_rotateleft; // -: Rotate left
    static Ref<CactusSymbol> sym_scale; // *: Scale width
    static Ref<CactusSymbol> sym_leaf; // L: Draw leaf
    static Ref<CactusSymbol> sym_pitchup; // &: Pitch up
    static Ref<CactusSymbol> sym_pitchdown; // ^: Pitch down
    static Ref<CactusSymbol> sym_rollright; // \: Roll right
    static Ref<CactusSymbol> sym_rollleft; // /: Roll left
    int depth = 0;

protected:
    static void _bind_methods();

public:
    CactusSymbol() : Symbol() {}
    CactusSymbol(String sym, Dictionary nextSym) : Symbol() {
        set_name(sym);
        set_rules(nextSym);
    }
    ~CactusSymbol() override;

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

#endif // CACTUS_SYMBOL 
