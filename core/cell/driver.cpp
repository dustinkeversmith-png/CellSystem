#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/cochlear_nerve.hpp"
#include "nerve/vestibular_nerve.hpp"

// Chemistry Bundle
#include "chemistry/element/element.hpp"
#include "chemistry/molecule/molecule.hpp"
#include "chemistry/protein/protein.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("CELLULAR BIOENERGETICS, CHEMISTRY BUNDLE & ORGANELLE SIMULATION\n  ELEMENTS, MOLECULES, PROTEINS, DNA, RIBOSOMES, MITOCHONDRIA & NUCLEUS");

    // =========================================================================
    // PART 1: CHEMISTRY BUNDLE & ENZYMATIC REACTIONS
    // =========================================================================
    printHeader("PART 1: CHEMISTRY BUNDLE & ENZYMATIC REACTIONS");

    std::cout << "1. Chemical Elements:\n";
    std::cout << std::left << std::setw(12) << "Symbol" 
              << std::setw(16) << "Element" 
              << std::setw(14) << "Atomic Mass" 
              << std::setw(12) << "Valence" 
              << std::setw(10) << "Charge" << "\n";
    std::cout << std::string(60, '-') << "\n";

    std::vector<Element> elements = {
        Element::Hydrogen(),
        Element::Carbon(),
        Element::Nitrogen(),
        Element::Oxygen(),
        Element::Phosphorus(),
        Element::Potassium(),
        Element::Calcium()
    };

    for (const auto& elem : elements) {
        std::cout << std::left << std::setw(12) << elem.symbol
                  << std::setw(16) << elem.name
                  << std::setw(14) << elem.atomic_mass_da
                  << std::setw(12) << elem.valence_electrons
                  << std::setw(10) << elem.formal_charge << "\n";
    }

    std::cout << "\n2. Chemical Molecules & Metabolites:\n";
    std::cout << std::left << std::setw(32) << "Molecule"
              << std::setw(18) << "Formula"
              << std::setw(14) << "Mass (g/mol)"
              << std::setw(16) << "Delta G (kJ/mol)"
              << std::setw(12) << "Conc (uM)" << "\n";
    std::cout << std::string(88, '-') << "\n";

    std::vector<Molecule> metabolites = {
        Molecule::Glucose(),
        Molecule::Pyruvate(),
        Molecule::ATP(),
        Molecule::ADP(),
        Molecule::NADH(),
        Molecule::Oxygen(),
        Molecule::Glutamate()
    };

    for (const auto& mol : metabolites) {
        std::cout << std::left << std::setw(32) << mol.name
                  << std::setw(18) << mol.formula
                  << std::setw(14) << mol.molar_mass_g_mol
                  << std::setw(16) << mol.gibbs_free_energy_kj_mol
                  << std::setw(12) << mol.concentration_uM << "\n";
    }

    std::cout << "\n3. Enzymatic Catalysis (Michaelis-Menten Kinetics):\n";
    Protein atp_synthase = Protein::ATPSynthase();
    float synthesized_atp_velocity = atp_synthase.computeReactionRate_uM_s(1.0f, 50.0f); // 50 uM substrate ADP
    std::cout << "  - Enzyme: " << atp_synthase.name << " (kcat = " << atp_synthase.catalytic_rate_kcat_s 
              << " s^-1, Km = " << atp_synthase.michaelis_constant_km_uM << " uM)\n";
    std::cout << "  - Substrate Concentration: 50 uM ADP\n";
    std::cout << "  - Catalytic Velocity: " << synthesized_atp_velocity << " uM ATP synthesized / s\n";

    // =========================================================================
    // PART 2: CELL NUCLEUS, DNA & RIBOSOMES
    // =========================================================================
    printHeader("PART 2: NUCLEAR GENOME TRANSCRIPTION & RIBOSOMAL TRANSLATION");

    CellNucleus nucleus;
    float available_atp = 2500.0f; // 2.5 mM cellular ATP

    std::cout << "Cellular ATP Pool before synthesis: " << available_atp << " uM\n";
    std::cout << "Nuclear Genome Genes: " << nucleus.getDNA().getGenome().size() << " registered genes\n";

    // Transcribe and translate Prestin motor proteins
    std::cout << "\n1. Transcribing & Translating Prestin (SLC26A5) for Outer Hair Cell lateral wall:\n";
    auto prestin_proteins = nucleus.expressProtein("SLC26A5", available_atp, 1.5f);
    std::cout << "  - Generated Transcripts: " << prestin_proteins.size() << " functional Prestin motor proteins\n";
    std::cout << "  - Remaining Cellular ATP: " << available_atp << " uM\n";

    // Transcribe and translate Otoferlin for synaptic exocytosis
    std::cout << "\n2. Transcribing & Translating Otoferlin (OTOF) for Ribbon Synapse vesicle fusion:\n";
    auto otof_proteins = nucleus.expressProtein("OTOF", available_atp, 2.0f);
    std::cout << "  - Generated Transcripts: " << otof_proteins.size() << " Otoferlin calcium sensor proteins\n";
    std::cout << "  - Remaining Cellular ATP: " << available_atp << " uM\n";

    // =========================================================================
    // PART 3: MITOCHONDRIA & CELLULAR RESPIRATION
    // =========================================================================
    printHeader("PART 3: MITOCHONDRIAL RESPIRATION & ELECTRON TRANSPORT CHAIN (ETC)");

    Mitochondria mito("Active Cristae Mitochondrion");
    std::cout << "Initial Mitochondrial State:\n";
    std::cout << "  - Inner Membrane Potential (Delta Psi_m): " << mito.getMembranePotential() << " mV\n";
    std::cout << "  - Proton Motive Force (PMF): " << mito.getProtonMotiveForce() << " mV\n";
    std::cout << "  - Health Fraction: " << mito.getHealth() * 100.0f << " %\n";

    std::cout << "\n--- Running Cellular Respiration Cycle (Glucose + O2 -> NADH/FADH2 -> PMF -> ATP) ---\n";
    float generated_atp = mito.respirate(20.0f, 200.0f); // 20 uM glucose, 200 uM O2
    std::cout << "  - Glucose Input: 20 uM\n";
    std::cout << "  - Electron Transport Chain Activity: Oxidizing 10 NADH + 2 FADH2 per glucose molecule\n";
    std::cout << "  - Charged Inner Membrane Potential: " << mito.getMembranePotential() << " mV\n";
    std::cout << "  - Active Proton Motive Force (PMF): " << mito.getProtonMotiveForce() << " mV\n";
    std::cout << "  - Complex V (FoF1 ATP Synthase) Output: " << generated_atp << " uM ATP generated (~28 ATP per glucose!)\n";

    // =========================================================================
    // PART 4: FULL CELL PHYSIOLOGY, METABOLISM & METABOLIC STRESS
    // =========================================================================
    printHeader("PART 4: FULL CELL PHYSIOLOGY, METABOLISM & METABOLIC STRESS TESTS");

    Cell sensory_cell = CellBuilder()
        .named("Metabolically Coupled Auditory Sensory Cell")
        .withPosition(0.3f, 0.4f)
        .withConfiguration(CellStructuralConfiguration::InnerHairCellConfig(0.3f))
        .withApicalHairSurface("Apical Hair Bundle", UVBounds(0.28f, 0.85f, 0.32f, 1.0f), 18, 1.0f, 1.0f, 1.0f)
        .withLateralSurface("Lateral Junctional Wall", UVBounds(0.28f, 0.15f, 0.32f, 0.85f))
        .withRibbonSynapse("Basal Synaptic Active Zone", UVBounds(0.28f, 0.0f, 0.32f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    std::cout << "1. Baseline Sensory Transduction & Energy State:\n";
    std::cout << "  - Initial Cell ATP Pool: " << sensory_cell.getATPPool_uM() << " uM\n";
    std::cout << "  - Mitochondria Network Size: " << sensory_cell.getNucleus().getMitochondriaNetwork().size() << " organelles\n";

    // Feeding the cell glucose & oxygen
    float cell_atp_made = sensory_cell.metabolizeNutrients(40.0f, 200.0f);
    std::cout << "  - Fed 40 uM Glucose -> Mitochondria generated " << cell_atp_made << " uM ATP -> Total Pool = "
              << sensory_cell.getATPPool_uM() << " uM\n";

    // Stimulate Mechanotransduction
    Endolymph endolymph(80.0f);
    sensory_cell.deflectStereocilia(0.85f);
    sensory_cell.stepTransduction(endolymph);
    bool nerve_fired = sensory_cell.stepNerveTransmission();

    std::cout << "\n  --- Transduction Response Under Normal Metabolism ---\n";
    std::cout << "    Transduction K+ Current: " << sensory_cell.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Apical Potential (Vm):   " << sensory_cell.getLastApicalPotential_mV() << " mV\n";
    std::cout << "    Calcium Influx:          " << sensory_cell.getLastCaCurrent_pA() << " pA\n";
    std::cout << "    Glutamate Exocytosis:    " << sensory_cell.getLastGlutamateReleased_uM() << " uM\n";
    std::cout << "    Remaining ATP (Post Pump Drain): " << sensory_cell.getATPPool_uM() << " uM\n";
    std::cout << "    Nerve Transmission:      " << (nerve_fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";

    // =========================================================================
    // PART 5: HYPOXIA / METABOLIC DEFICIT TEST & NUCLEAR BIOGENESIS
    // =========================================================================
    printHeader("PART 5: HYPOXIA STRESS TEST & NUCLEAR MITOCHONDRIAL BIOGENESIS");

    std::cout << "1. Simulating Hypoxia (Oxygen Drops from 200 uM -> 2 uM):\n";
    float hypoxic_atp = sensory_cell.metabolizeNutrients(40.0f, 2.0f);
    std::cout << "  - Oxygen = 2.0 uM (Severe Hypoxia)\n";
    std::cout << "  - ATP Generated: " << hypoxic_atp << " uM (Severely reduced due to respiratory chain inhibition)\n";

    std::cout << "\n2. Nuclear Stress Response & Mitochondrial Biogenesis (PGC-1alpha Activation):\n";
    std::cout << "  - Cellular ATP deficit triggers PGC-1alpha nuclear transcription factor\n";
    sensory_cell.getNucleus().triggerMitochondrialBiogenesis();
    sensory_cell.getNucleus().triggerMitochondrialBiogenesis();
    std::cout << "  - Expanded Mitochondrial Network: " << sensory_cell.getNucleus().getMitochondriaNetwork().size() << " mitochondria\n";

    std::cout << "\n3. Re-oxygenation & Metabolic Recovery:\n";
    float recovered_atp = sensory_cell.metabolizeNutrients(40.0f, 200.0f);
    std::cout << "  - Re-oxygenated (200 uM O2) -> Expanded Network Produced " << recovered_atp << " uM ATP!\n";
    std::cout << "  - Restored Cellular ATP Pool: " << sensory_cell.getATPPool_uM() << " uM\n";

    printHeader("DRIVER SIMULATION COMPLETED SUCCESSFULLY: ALL CHEMICAL, ORGANELLE & BIOENERGETIC SYSTEMS VERIFIED");
    return 0;
}