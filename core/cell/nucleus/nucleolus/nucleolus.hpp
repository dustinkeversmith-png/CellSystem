#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
#include "chemistry/protein/protein.hpp"
#include "cell/nucleus/ribosome/ribosome.hpp"

/**
 * @brief Nucleolus: Nuclear sub-compartment governing rRNA transcription and ribosome assembly.
 * Models liquid-liquid phase condensation and transient association of nucleolar proteins
 * facilitating progressive ribosomal biogenesis.
 */
class Nucleolus {
private:
    std::string name_{"Nucleolus"};
    float size_um_{1.8f};
    int nucleolar_organizer_regions_count_{10}; // 10 NORs in human genome (acrocentric chromosomes)
    float rna_pol_i_transcription_rate_{120.0f}; // Transcripts per minute
    float nucleolar_protein_association_strength_{1.0f}; // Dynamic phase-separated condensation factor

    // Ribosomal RNA Pools
    float pre_45s_rrna_pool_uM_{25.0f};
    float mature_18s_rrna_pool_uM_{50.0f};
    float mature_28s_rrna_pool_uM_{50.0f};

    // Subunit Assembly Pools
    int pre_40s_small_subunits_assembled_{0};
    int pre_60s_large_subunits_assembled_{0};
    int mature_ribosomes_exported_{0};

public:
    Nucleolus() = default;
    explicit Nucleolus(const std::string& name, float size = 1.8f)
        : name_(name), size_um_(size) {}

    /**
     * @brief Synthesize 45S pre-rRNA via RNA Polymerase I and process into mature rRNAs.
     */
    void transcribeAndProcessRRNA(float atp_available, float duration_minutes = 1.0f) {
        if (atp_available < 10.0f) return;

        // RNA Pol I transcription rate increases with nucleolar condensation
        float new_45s = rna_pol_i_transcription_rate_ * duration_minutes * nucleolar_protein_association_strength_ * 0.1f;
        pre_45s_rrna_pool_uM_ += new_45s;

        // Cleavage into 18S (small subunit) and 28S/5.8S (large subunit) rRNAs
        float processed = pre_45s_rrna_pool_uM_ * 0.6f;
        pre_45s_rrna_pool_uM_ -= processed;
        mature_18s_rrna_pool_uM_ += processed;
        mature_28s_rrna_pool_uM_ += processed;
    }

    /**
     * @brief Assemble ribosomal proteins and rRNAs into 40S small and 60S large subunits.
     * Demonstrates transient association: ongoing assembly recruits further nucleolar components,
     * accelerating subsequent assembly rounds.
     */
    std::vector<Ribosome> assembleRibosomes(float& available_atp_uM, int desired_ribosome_count) {
        std::vector<Ribosome> newly_assembled;
        if (desired_ribosome_count <= 0 || available_atp_uM < 20.0f) return newly_assembled;

        // Transient association feedback: assembling ribosomes stabilizes nucleolar protein network
        nucleolar_protein_association_strength_ = std::min(2.5f, nucleolar_protein_association_strength_ + 0.15f * desired_ribosome_count);

        int max_possible = static_cast<int>(std::min({
            mature_18s_rrna_pool_uM_ * 0.5f,
            mature_28s_rrna_pool_uM_ * 0.5f,
            available_atp_uM / 15.0f,
            static_cast<float>(desired_ribosome_count)
        }));

        for (int i = 0; i < max_possible; ++i) {
            pre_40s_small_subunits_assembled_++;
            pre_60s_large_subunits_assembled_++;
            mature_18s_rrna_pool_uM_ -= 1.0f;
            mature_28s_rrna_pool_uM_ -= 1.0f;
            available_atp_uM -= 15.0f;

            // Form complete 80S cytosolic ribosome and export to cytoplasm
            mature_ribosomes_exported_++;
            newly_assembled.emplace_back("Nucleolus-Derived 80S Ribosome #" + std::to_string(mature_ribosomes_exported_), 8.5f);
        }

        return newly_assembled;
    }

    void reset() {
        pre_45s_rrna_pool_uM_ = 25.0f;
        mature_18s_rrna_pool_uM_ = 50.0f;
        mature_28s_rrna_pool_uM_ = 50.0f;
        pre_40s_small_subunits_assembled_ = 0;
        pre_60s_large_subunits_assembled_ = 0;
        mature_ribosomes_exported_ = 0;
        nucleolar_protein_association_strength_ = 1.0f;
    }

    const std::string& getName() const { return name_; }
    float getAssociationStrength() const { return nucleolar_protein_association_strength_; }
    float get18SrRNAPool() const { return mature_18s_rrna_pool_uM_; }
    float get28SrRNAPool() const { return mature_28s_rrna_pool_uM_; }
    int getExportedRibosomeCount() const { return mature_ribosomes_exported_; }
};
