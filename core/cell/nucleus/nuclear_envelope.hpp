#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>

/**
 * @brief Nuclear Pore Complex (NPC) regulating macromolecular transport between nucleus and cytoplasm.
 */
struct NuclearPoreComplex {
    int nucleoporin_protein_count{30};
    float diameter_nm{120.0f};
    float transport_channel_cutoff_kda{40.0f}; // Passive diffusion limit ~40 kDa; larger requires Importin/Exportin
    bool is_intact{true};
};

/**
 * @brief Nuclear Envelope and Lamina governing structural integrity, chromatin anchoring,
 * and cell cycle-dependent mitotic disassembly and post-mitotic reassembly.
 */
class NuclearEnvelope {
public:
    enum class EnvelopeState {
        Intact_Interphase,
        Disassembling_Prophase,
        Fully_Disassembled_Metaphase,
        Reassembling_Telophase
    };

private:
    std::string name_{"Nuclear Envelope"};
    EnvelopeState state_{EnvelopeState::Intact_Interphase};
    float lamina_phosphorylation_fraction_{0.05f}; // Low in interphase (<0.1), high in mitosis (>0.85)
    int total_nuclear_pore_count_{3000};
    int active_intact_npc_count_{3000};
    float membrane_vesicle_dispersion_fraction_{0.0f}; // 0.0 = continuous envelope; 1.0 = fully vesiculated

public:
    NuclearEnvelope() = default;

    /**
     * @brief Initiates mitotic nuclear envelope breakdown (NEBD) via CDK1/Cyclin B lamin phosphorylation.
     */
    void disassembleForMitosis() {
        state_ = EnvelopeState::Disassembling_Prophase;
        lamina_phosphorylation_fraction_ = 0.95f; // Phosphorylation of Ser/Thr on Lamin A/B/C
        active_intact_npc_count_ = 0;             // NPCs dissociate into nucleoporin subcomplexes
        membrane_vesicle_dispersion_fraction_ = 1.0f; // Envelope fragments into ER-associated vesicles
        state_ = EnvelopeState::Fully_Disassembled_Metaphase;
    }

    /**
     * @brief Post-mitotic nuclear envelope reassembly during telophase via phosphatase dephosphorylation.
     */
    void reassembleAfterMitosis() {
        state_ = EnvelopeState::Reassembling_Telophase;
        lamina_phosphorylation_fraction_ = 0.05f; // Dephosphorylation by PP1/PP2A phosphatases
        membrane_vesicle_dispersion_fraction_ = 0.0f; // Vesicle fusion around daughter chromosomes
        active_intact_npc_count_ = total_nuclear_pore_count_; // NPCs reassemble into pore channels
        state_ = EnvelopeState::Intact_Interphase;
    }

    bool isIntact() const { return state_ == EnvelopeState::Intact_Interphase; }
    EnvelopeState getState() const { return state_; }
    float getPhosphorylationLevel() const { return lamina_phosphorylation_fraction_; }
    int getActiveNPCCount() const { return active_intact_npc_count_; }
    float getVesicleDispersion() const { return membrane_vesicle_dispersion_fraction_; }
    const std::string& getName() const { return name_; }
};
