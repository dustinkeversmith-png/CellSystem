#pragma once
#include <string>
#include <vector>
#include <memory>
#include <cmath>
#include <iostream>
#include "cell/dna/dna.hpp"
#include "chemistry/protein/protein.hpp"
#include "chemistry/molecule/molecule.hpp"

/**
 * @brief 80S Eukaryotic Ribosome translation complex (40S small subunit + 60S large subunit).
 * Translates mRNA codons into polypeptide chains, coupling peptide bond formation to ATP/GTP hydrolysis.
 */
class Ribosome {
private:
    std::string name_{"80S Cytosolic Ribosome"};
    float translation_rate_aa_per_s_{8.0f}; // ~8 amino acids per second
    float atp_cost_per_amino_acid_{4.0f};   // ~4 ATP/GTP equivalents per peptide bond
    int total_proteins_synthesized_{0};
    float total_atp_consumed_{0.0f};

public:
    Ribosome() = default;
    explicit Ribosome(const std::string& name, float rate_aa_s = 8.0f)
        : name_(name), translation_rate_aa_per_s_(rate_aa_s) {}

    /**
     * @brief Translates an mRNA transcript into active protein copies, drawing from the cellular ATP pool.
     * @param transcript The mRNA to translate
     * @param available_atp_uM Available cellular ATP
     * @param synthesized_proteins Output vector receiving completed protein products
     * @return Total ATP (uM) consumed during this translation cycle
     */
    float translate(
        const mRNA& transcript,
        float& available_atp_uM,
        std::vector<Protein>& synthesized_proteins
    ) {
        if (transcript.transcript_copies <= 0 || transcript.codon_count <= 0) {
            return 0.0f;
        }

        int aa_count = transcript.codon_count;
        float atp_needed_per_copy = static_cast<float>(aa_count) * atp_cost_per_amino_acid_ * 0.01f; // Scaled uM
        float total_atp_needed = atp_needed_per_copy * static_cast<float>(transcript.transcript_copies);

        int successful_copies = 0;
        if (available_atp_uM >= total_atp_needed) {
            successful_copies = transcript.transcript_copies;
            available_atp_uM -= total_atp_needed;
            total_atp_consumed_ += total_atp_needed;
        } else {
            // Partial translation under ATP deficit
            successful_copies = static_cast<int>(available_atp_uM / std::max(0.1f, atp_needed_per_copy));
            float atp_used = static_cast<float>(successful_copies) * atp_needed_per_copy;
            available_atp_uM -= atp_used;
            total_atp_consumed_ += atp_used;
        }

        for (int i = 0; i < successful_copies; ++i) {
            synthesized_proteins.push_back(transcript.target_protein_template);
            total_proteins_synthesized_++;
        }

        return total_atp_needed;
    }

    void reset() {
        total_proteins_synthesized_ = 0;
        total_atp_consumed_ = 0.0f;
    }

    const std::string& getName() const { return name_; }
    int getTotalProteinsSynthesized() const { return total_proteins_synthesized_; }
    float getTotalATPConsumed() const { return total_atp_consumed_; }
};
