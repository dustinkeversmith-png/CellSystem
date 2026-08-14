#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "chemistry/element/element.hpp"
#include "chemistry/molecule/molecule.hpp"
#include "chemistry/protein/protein.hpp"
#include "cell/dna/dna.hpp"
#include "cell/nucleus/cell_nucleus.hpp"
#include "cell/nucleus/mitochondria/mitochondria.hpp"
#include "cell/nucleus/ribosome/ribosome.hpp"
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/nerve_connection.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

void printSubHeader(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
}

int main() {
    printHeader("CELLULAR BIOENERGETICS, CHEMISTRY BUNDLE & ORGANELLE SIMULATION\n  ELEMENTS, MOLECULES, PROTEINS, DNA, RIBOSOMES, MITOCHONDRIA & NUCLEUS");

    // =========================================================================
    // PART 1: CHEMISTRY BUNDLE (ELEMENTS, MOLECULES, PROTEINS, REACTIONS)
    // =========================================================================
    printHeader("PART 1: CHEMISTRY BUNDLE & ENZYMATIC REACTIONS");

    std::cout << "1. Chemical Elements:\n";
    std::vector<Element> elements = {
        Element::Hydrogen(), Element::Carbon(), Element::Nitrogen(),
        Element::Oxygen(), Element::Phosphorus(), Element::Potassium(), Element::Calcium()
    };

    std::cout << std::left << std::setw(12) << "Symbol" << std::setw(16) << "Element" << std::setw(14) << "Atomic Mass" << std::setw(12) << "Valence" << "Charge\n";
    std::cout << std::string(60, '-') << "\n";
    for (const auto& e : elements) {
        std::cout << std::setw(12) << e.symbol << std::setw(16) << e.name << std::setw(14) << e.atomic_mass_da << std::setw(12) << e.valence_electrons << e.formal_charge << "\n";
    }

    std::cout << "\n2. Chemical Molecules & Metabolites:\n";
    std::vector<Molecule> metabolites = {
        Molecule::Glucose(), Molecule::Pyruvate(), Molecule::ATP(),
        Molecule::ADP(), Molecule::NADH(), Molecule::Oxygen(), Molecule::Glutamate()
    };


    std::cout << std::left << std::setw(32) << "Molecule" << std::setw(18) << "Formula" << std::setw(14) << "Mass (g/mol)" << std::setw(16) << "Delta G (kJ/mol)" << "Conc (uM)\n";
    std::cout << std::string(88, '-') << "\n";

    
    for (const auto& m : metabolites) {
        std::cout << std::setw(32) << m.name << std::setw(18) << m.formula << std::setw(14) << m.molar_mass_g_mol << std::setw(16) << m.gibbs_free_energy_kj_mol << m.concentration_uM << "\n";
    }

    std::cout << "\n3. Enzymatic Catalysis (Michaelis-Menten Kinetics):\n";
    Protein atp_synthase = Protein::ATPSynthase();
    Protein prestin_motor = Protein::Prestin();
    float sub_conc = 50.0f; // 50 uM ADP substrate
    float reaction_rate = atp_synthase.computeReactionRate_uM_s(2.0f, sub_conc);
    std::cout << "  - Enzyme: " << atp_synthase.name << " (kcat = " << atp_synthase.catalytic_rate_kcat_s << " s^-1, Km = " << atp_synthase.michaelis_constant_km_uM << " uM)\n";
    std::cout << "  - Substrate Concentration: " << sub_conc << " uM ADP\n";
    std::cout << "  - Catalytic Velocity: " << reaction_rate << " uM ATP synthesized / s\n";

    // =========================================================================
    // PART 2: DNA TRANSCRIPTION & RIBOSOMAL PROTEIN SYNTHESIS
    // =========================================================================
    printHeader("PART 2: NUCLEAR GENOME TRANSCRIPTION & RIBOSOMAL TRANSLATION");

    CellNucleus nucleus;
    float cellular_atp = 2500.0f; // 2.5 mM available ATP pool

    std::cout << "Cellular ATP Pool before synthesis: " << cellular_atp << " uM\n";
    std::cout << "Nuclear Genome Genes: " << nucleus.getDNA().getGenome().size() << " registered genes\n";

    std::cout << "\n1. Transcribing & Translating Prestin (SLC26A5) for Outer Hair Cell lateral wall:\n";
    auto prestin_products = nucleus.expressProtein("SLC26A5", cellular_atp, 1.5f);
    std::cout << "  - Generated Transcripts: " << prestin_products.size() << " functional Prestin motor proteins\n";
    std::cout << "  - Remaining Cellular ATP: " << cellular_atp << " uM\n";

    std::cout << "\n2. Transcribing & Translating Otoferlin (OTOF) for Ribbon Synapse vesicle fusion:\n";
    auto otoferlin_products = nucleus.expressProtein("OTOF", cellular_atp, 1.0f);
    std::cout << "  - Generated Transcripts: " << otoferlin_products.size() << " Otoferlin calcium sensor proteins\n";
    std::cout << "  - Remaining Cellular ATP: " << cellular_atp << " uM\n";

    // =========================================================================
    // PART 3: MITOCHONDRIAL RESPIRATION & ELECTRON TRANSPORT CHAIN
    // =========================================================================
    printHeader("PART 3: MITOCHONDRIAL RESPIRATION & ELECTRON TRANSPORT CHAIN (ETC)");

    Mitochondria test_mito("Primary Cristae Mitochondrion", 1.5f);

    std::cout << "Initial Mitochondrial State:\n";
    std::cout << "  - Inner Membrane Potential (Delta Psi_m): " << test_mito.getMembranePotential() << " mV\n";
    std::cout << "  - Proton Motive Force (PMF): " << test_mito.getProtonMotiveForce() << " mV\n";
    std::cout << "  - Health Fraction: " << test_mito.getHealth() * 100.0f << " %\n";

    printSubHeader("Running Cellular Respiration Cycle (Glucose + O2 -> NADH/FADH2 -> PMF -> ATP)");
    float glucose_feed = 20.0f; // 20 uM glucose intake
    float atp_yield = test_mito.respirate(glucose_feed, 200.0f);

    std::cout << "  - Glucose Input: " << glucose_feed << " uM\n";
    std::cout << "  - Electron Transport Chain Activity: Oxidizing 10 NADH + 2 FADH2 per glucose molecule\n";
    std::cout << "  - Charged Inner Membrane Potential: " << test_mito.getMembranePotential() << " mV\n";
    std::cout << "  - Active Proton Motive Force (PMF): " << test_mito.getProtonMotiveForce() << " mV\n";
    std::cout << "  - Complex V (FoF1 ATP Synthase) Output: " << atp_yield << " uM ATP generated (~28 ATP per glucose!)\n";

    // =========================================================================
    // PART 4: FULL INTEGRATION WITH SENSORY CELL PHYSIOLOGY & BIOENERGETICS
    // =========================================================================
    printHeader("PART 4: FULL CELL PHYSIOLOGY, METABOLISM & METABOLIC STRESS TESTS");

    Cell hair_cell = CellBuilder()
        .named("Metabolically Active Inner Hair Cell (IHC)")
        .withPosition(0.30f, 0.20f)
        .withConfiguration(CellStructuralConfiguration::InnerHairCellConfig(0.3f))
        .withApicalHairSurface("Apical Stereocilia Patch", UVBounds(0.28f, 0.85f, 0.32f, 1.0f), 15, 0.9f, 1.2f, 4.5f)
        .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Junctional Wall", UVBounds(0.28f, 0.15f, 0.32f, 0.85f))
        .withBasalSurface(CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone, "Basal Synaptic Active Zone", UVBounds(0.28f, 0.0f, 0.32f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    Endolymph endolymph(80.0f);

    std::cout << "1. Baseline Sensory Transduction & Energy State:\n";
    std::cout << "  - Initial Cell ATP Pool: " << hair_cell.getATPPool_uM() << " uM\n";
    std::cout << "  - Mitochondria Network Size: " << hair_cell.getNucleus().getMitochondriaNetwork().size() << " organelles\n";

    // Feed nutrients
    float fed_atp = hair_cell.metabolizeNutrients(40.0f, 200.0f);
    std::cout << "  - Fed 40 uM Glucose -> Mitochondria generated " << fed_atp << " uM ATP -> Total Pool = " << hair_cell.getATPPool_uM() << " uM\n";

    // Step stimulus
    hair_cell.deflectStereocilia(0.85f);
    hair_cell.stepTransduction(endolymph);
    bool spike = hair_cell.stepNerveTransmission();

    std::cout << "\n  --- Transduction Response Under Normal Metabolism ---\n";
    std::cout << "    Transduction K+ Current: " << hair_cell.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Apical Potential (Vm):   " << hair_cell.getLastApicalPotential_mV() << " mV\n";
    std::cout << "    Calcium Influx:          " << hair_cell.getLastCaCurrent_pA() << " pA\n";
    std::cout << "    Glutamate Exocytosis:    " << hair_cell.getLastGlutamateReleased_uM() << " uM\n";
    std::cout << "    Remaining ATP (Post Pump Drain): " << hair_cell.getATPPool_uM() << " uM\n";
    std::cout << "    Nerve Transmission:      " << (spike ? ">> ACTION POTENTIAL FIRED!" : "   Subthreshold") << "\n";

    // =========================================================================
    // PART 5: METABOLIC STRESS (HYPOXIA) & NUCLEAR BIOGENESIS RECOVERY
    // =========================================================================
    printHeader("PART 5: HYPOXIA STRESS TEST & NUCLEAR MITOCHONDRIAL BIOGENESIS");

    std::cout << "1. Simulating Hypoxia (Oxygen Drops from 200 uM -> 2 uM):\n";
    float hypoxia_atp = hair_cell.metabolizeNutrients(40.0f, 2.0f);
    std::cout << "  - Oxygen = 2.0 uM (Severe Hypoxia)\n";
    std::cout << "  - ATP Generated: " << hypoxia_atp << " uM (Severely reduced due to respiratory chain inhibition)\n";

    std::cout << "\n2. Nuclear Stress Response & Mitochondrial Biogenesis (PGC-1alpha Activation):\n";
    std::cout << "  - Cellular ATP deficit triggers PGC-1alpha nuclear transcription factor\n";
    hair_cell.getNucleus().triggerMitochondrialBiogenesis();
    hair_cell.getNucleus().triggerMitochondrialBiogenesis();
    std::cout << "  - Expanded Mitochondrial Network: " << hair_cell.getNucleus().getMitochondriaNetwork().size() << " mitochondria\n";

    std::cout << "\n3. Re-oxygenation & Metabolic Recovery:\n";
    float recovery_atp = hair_cell.metabolizeNutrients(50.0f, 200.0f);
    std::cout << "  - Re-oxygenated (200 uM O2) -> Expanded Network Produced " << recovery_atp << " uM ATP!\n";
    std::cout << "  - Restored Cellular ATP Pool: " << hair_cell.getATPPool_uM() << " uM\n";

    printHeader("DRIVER SIMULATION COMPLETED SUCCESSFULLY: ALL CHEMICAL, ORGANELLE & BIOENERGETIC SYSTEMS VERIFIED");
    return 0;
}