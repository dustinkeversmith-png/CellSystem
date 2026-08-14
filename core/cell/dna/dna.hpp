#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include <iostream>
#include "chemistry/protein/protein.hpp"

/**
 * @brief Messenger RNA (mRNA) transcript carrying genetic instructions from DNA to Ribosomes.
 */
struct mRNA {
    std::string gene_symbol{"GENE1"};
    std::string sequence_code{"AUG...UAA"};
    int codon_count{400};
    int transcript_copies{1};
    float half_life_minutes{60.0f};
    Protein target_protein_template{};

    mRNA() = default;
    mRNA(const std::string& gene, int codons, int copies, const Protein& prot_template)
        : gene_symbol(gene), codon_count(codons), transcript_copies(copies), target_protein_template(prot_template) {}
};

/**
 * @brief Gene unit encoded in the nuclear genome.
 */
struct Gene {
    std::string symbol{"GENE1"};
    std::string name{"Generic Gene"};
    int base_pairs{1200};
    float promoter_strength{1.0f}; // Baseline basal transcription rate
    Protein product_protein{};

    Gene() = default;
    Gene(const std::string& sym, const std::string& gname, int bp, float prom, const Protein& prod)
        : symbol(sym), name(gname), base_pairs(bp), promoter_strength(prom), product_protein(prod) {}
};

/**
 * @brief Nuclear DNA holding the cellular genome, responding to transcription factors,
 * and transcribing mRNA transcripts for ribosomal translation.
 */
class DNA {
private:
    std::unordered_map<std::string, Gene> genome_{};
    int total_base_pairs_{300000000}; // ~3 billion bp diploid genome representation

public:
    DNA() {
        initializeDefaultGenome();
    }

    void initializeDefaultGenome() {
        genome_["ATOH1"]    = Gene("ATOH1", "Atoh1 Sensory Differentiation Factor", 1062, 1.2f, Protein::Atoh1_Factor());
        genome_["SLC26A5"]  = Gene("SLC26A5", "Prestin Electromotile Motor", 2235, 1.5f, Protein::Prestin());
        genome_["OTOF"]     = Gene("OTOF", "Otoferlin Synaptic Vesicle Fusion Sensor", 5991, 1.0f, Protein::Otoferlin());
        genome_["ATP5F1A"]  = Gene("ATP5F1A", "Mitochondrial ATP Synthase Subunit", 1650, 2.0f, Protein::ATPSynthase());
        genome_["NDUFS1"]   = Gene("NDUFS1", "NADH Dehydrogenase Complex I", 2100, 1.8f, Protein::NADHDehydrogenase());
        genome_["COX1"]     = Gene("COX1", "Cytochrome c Oxidase Complex IV", 1530, 1.8f, Protein::CytochromeCOxidase());
        genome_["ACTB"]     = Gene("ACTB", "Stereocilia Beta/Gamma Actin", 1125, 2.5f, Protein::ActinFilament());
    }

    void addGene(const Gene& gene) {
        genome_[gene.symbol] = gene;
    }

    bool hasGene(const std::string& symbol) const {
        return genome_.find(symbol) != genome_.end();
    }

    const Gene& getGene(const std::string& symbol) const {
        return genome_.at(symbol);
    }

    /**
     * @brief Transcribes a target gene into mRNA transcripts based on transcription factor activation.
     */
    mRNA transcribe(const std::string& gene_symbol, float transcription_factor_stimulus = 1.0f) const {
        if (!hasGene(gene_symbol)) {
            return mRNA("UNKNOWN", 100, 0, Protein());
        }
        const auto& gene = genome_.at(gene_symbol);
        int copies = static_cast<int>(std::round(gene.promoter_strength * transcription_factor_stimulus * 5.0f));
        copies = std::max(1, copies);

        return mRNA(gene.symbol, gene.base_pairs / 3, copies, gene.product_protein);
    }

    const std::unordered_map<std::string, Gene>& getGenome() const { return genome_; }
};