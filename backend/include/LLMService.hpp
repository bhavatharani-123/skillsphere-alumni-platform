#ifndef LLM_SERVICE_HPP
#define LLM_SERVICE_HPP

#include "Student.hpp"
#include "RoadmapGenerator.hpp"
#include <string>
#include <cstdlib>

// OOP Pillar: Abstraction — Abstracts the roadmap intelligence source, providing seamless fallback between local algorithmic generation and cloud LLM APIs without affecting client code.
class LLMService {
public:
    explicit LLMService(RoadmapGenerator& roadmapGen);
    ~LLMService();

    // Generates a structured roadmap JSON string. Uses local algorithmic generator by default,
    // or calls external LLM API if LLM_API_KEY environment variable is configured.
    std::string getEnrichedRoadmap(const Student& student);

private:
    RoadmapGenerator& roadmapGen_;
    std::string apiKey_;

    // Helper method stub simulating or executing HTTP request to OpenAI / Gemini REST endpoint
    std::string callLLMApi(const std::string& prompt, const std::string& fallbackJson);
};

#endif // LLM_SERVICE_HPP
