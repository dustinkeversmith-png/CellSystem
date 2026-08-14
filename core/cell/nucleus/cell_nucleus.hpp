#pragma once
#include <vector>
#include <string>
#include <memory>
#include <iostream>
#include "receptors/cell_nucleus_receptor.hpp"
#include "cell/dna/dna.hpp"
#include "cell/nucleus/mitochondria/mitochondria.hpp"
#include "cell/nucleus/ribosome/ribosome.hpp"

/**
 * @brief Cell Nucleus: Master regulatory organelle governing genomic transcription,
 * ribosomal translation, and mitochondrial bioenergetics.
 */
class CellNucleus {
private:
    std::string name_{"Cell Nucleus"};
    std::vector<CellNucleusReceptor> receptors_{};
    
    DNA dna_{};

    std::vector<Mitochondria> mitochondria_network_{};
    std::vector<Ribosome> ribosomes_{};
    std::vector<Protein> synthesized_proteins_{};

    // Tracking
    int transcription_events_{0};
    int translation_events_{0};

public:
    CellNucleus() {
        // Core nuclear transcription factor receptors
        receptors_.emplace_back("Atoh1");
        receptors_.emplace_back("Pou4f3");
        receptors_.emplace_back("PGC-1alpha"); // Master regulator of mitochondrial biogenesis

        // Initialize default mitochondrial network (~4-8 mitochondria per hair cell active zone)
        mitochondria_network_.emplace_back("Apical Mitochondrion 1", 1.0f);
        mitochondria_network_.emplace_back("Sub-Cuticular Mitochondrion 2", 1.2f);
        mitochondria_network_.emplace_back("Perinuclear Mitochondrion 3", 1.4f);
        mitochondria_network_.emplace_back("Basolateral Synaptic Mitochondrion 4", 1.5f);

        // Initialize ribosomes
        ribosomes_.emplace_back("Cytosolic 80S Ribosome Cluster A", 8.0f);
        ribosomes_.emplace_back("Perinuclear Rough-ER Ribosome Cluster B", 10.0f);
    }

    void addReceptor(const CellNucleusReceptor& rec) {
        receptors_.push_back(rec);
    }

    /**
     * @brief Transcribes a gene from DNA into mRNA transcripts
     */
    mRNA transcribeGene(const std::string& gene_symbol, float tf_stimulus = 1.0f) {
        transcription_events_++;
        return dna_.transcribe(gene_symbol, tf_stimulus);
    }

    /**
     * @brief Translates an mRNA transcript into active protein products using Ribosomes and ATP
     */
    std::vector<Protein> translateTranscript(const mRNA& transcript, float& available_atp_uM) {
        std::vector<Protein> new_proteins;
        if (ribosomes_.empty()) return new_proteins;

        // Distribute translation load across ribosomal clusters
        for (auto& ribo : ribosomes_) {
            ribo.translate(transcript, available_atp_uM, new_proteins);
        }

        translation_events_ += static_cast<int>(new_proteins.size());
        for (const auto& p : new_proteins) {
            synthesized_proteins_.push_back(p);
        }
        return new_proteins;
    }

    /**
     * @brief Complete Gene Expression pipeline: DNA transcription -> Ribosomal translation -> Functional Protein
     */
    std::vector<Protein> expressProtein(const std::string& gene_symbol, float& available_atp_uM, float tf_stimulus = 1.0f) {
        mRNA transcript = transcribeGene(gene_symbol, tf_stimulus);
        return translateTranscript(transcript, available_atp_uM);
    }

    /**
     * @brief Runs cellular respiration across all mitochondria in the network to generate ATP
     */
    float respirateMitochondria(float glucose_intake_uM, float oxygen_uM = 200.0f) {
        if (mitochondria_network_.empty()) return 0.0f;
        float glucose_per_mitochondria = glucose_intake_uM / static_cast<float>(mitochondria_network_.size());
        float total_atp = 0.0f;

        for (auto& mito : mitochondria_network_) {
            total_atp += mito.respirate(glucose_per_mitochondria, oxygen_uM);
        }
        return total_atp;
    }

    /**
     * @brief Stimulates mitochondrial biogenesis (creating new mitochondria) via PGC-1alpha
     */
    void triggerMitochondrialBiogenesis() {
        size_t count = mitochondria_network_.size() + 1;
        mitochondria_network_.emplace_back("Biogenesis Mitochondrion " + std::to_string(count), 1.1f);
    }

    void reset() {
        for (auto& mito : mitochondria_network_) {
            mito.reset();
        }
        for (auto& ribo : ribosomes_) {
            ribo.reset();
        }
        synthesized_proteins_.clear();
        transcription_events_ = 0;
        translation_events_ = 0;
    }

    DNA& getDNA() { return dna_; }
    const DNA& getDNA() const { return dna_; }
    std::vector<Mitochondria>& getMitochondriaNetwork() { return mitochondria_network_; }
    const std::vector<Mitochondria>& getMitochondriaNetwork() const { return mitochondria_network_; }
    std::vector<Ribosome>& getRibosomes() { return ribosomes_; }
    const std::vector<Ribosome>& getRibosomes() const { return ribosomes_; }
    const std::vector<CellNucleusReceptor>& getReceptors() const { return receptors_; }
    const std::vector<Protein>& getSynthesizedProteins() const { return synthesized_proteins_; }
    int getTranscriptionEvents() const { return transcription_events_; }
    int getTranslationEvents() const { return translation_events_; }
};