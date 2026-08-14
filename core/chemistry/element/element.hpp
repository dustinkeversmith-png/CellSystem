#pragma once
#include <string>
#include <iostream>

/**
 * @brief Chemical Element with periodic table properties, atomic mass, valence, and charge.
 */
struct Element {
    std::string name{"Hydrogen"};
    std::string symbol{"H"};
    int atomic_number{1};
    float atomic_mass_da{1.008f}; // Daltons (g/mol)
    int valence_electrons{1};
    int formal_charge{0};
    float electronegativity{2.20f};

    Element() = default;
    Element(const std::string& elem_name, const std::string& elem_symbol, int z, float mass, int valence, int charge, float en)
        : name(elem_name), symbol(elem_symbol), atomic_number(z), atomic_mass_da(mass),
          valence_electrons(valence), formal_charge(charge), electronegativity(en) {}

    // Factory helper functions for biological elements
    static Element Hydrogen()   { return Element("Hydrogen", "H", 1, 1.008f, 1, 0, 2.20f); }
    static Element Carbon()     { return Element("Carbon", "C", 6, 12.011f, 4, 0, 2.55f); }
    static Element Nitrogen()   { return Element("Nitrogen", "N", 7, 14.007f, 5, 0, 3.04f); }
    static Element Oxygen()     { return Element("Oxygen", "O", 8, 15.999f, 6, 0, 3.44f); }
    static Element Phosphorus() { return Element("Phosphorus", "P", 15, 30.974f, 5, 0, 2.19f); }
    static Element Sulfur()     { return Element("Sulfur", "S", 16, 32.065f, 6, 0, 2.58f); }
    static Element Potassium()  { return Element("Potassium", "K", 19, 39.098f, 1, 1, 0.82f); }
    static Element Sodium()     { return Element("Sodium", "Na", 11, 22.990f, 1, 1, 0.93f); }
    static Element Calcium()    { return Element("Calcium", "Ca", 20, 40.078f, 2, 2, 1.00f); }
    static Element Magnesium()  { return Element("Magnesium", "Mg", 12, 24.305f, 2, 2, 1.31f); }
    static Element Chlorine()   { return Element("Chlorine", "Cl", 17, 35.453f, 7, -1, 3.16f); }
};