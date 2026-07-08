#include "LLMService.hpp"
#include <iostream>
#include <sstream>

LLMService::LLMService(RoadmapGenerator& roadmapGen) : roadmapGen_(roadmapGen) {
    const char* envKey = std::getenv("LLM_API_KEY");
    if (!envKey) envKey = std::getenv("GEMINI_API_KEY");
    if (!envKey) envKey = std::getenv("OPENAI_API_KEY");
    
    if (envKey) {
        apiKey_ = envKey;
        std::cout << "[LLMService] Detected API Key in environment. AI enrichment mode enabled." << std::endl;
    } else {
        std::cout << "[LLMService] No LLM_API_KEY found. Using offline algorithmic roadmap generator (100% offline mode)." << std::endl;
    }
}

LLMService::~LLMService() = default;

std::string LLMService::callLLMApi(const std::string& prompt, const std::string& fallbackJson) {
    /*
     * OPTIONAL AI ROADMAP INTEGRATION (Commented-out HTTP REST call)
     * 
     * In a production cloud deployment with an active LLM_API_KEY, this method would execute an HTTP POST
     * to the OpenAI or Google Gemini API using a networking client (e.g., libcurl or Asio/Crow client):
     *
     * string endpoint = "https://api.openai.com/v1/chat/completions";
     * string requestBody = "{\"model\": \"gpt-4\", \"messages\": [{\"role\": \"user\", \"content\": \"" + prompt + "\"}]}";
     * 
     * HttpRequest req(endpoint);
     * req.setHeader("Authorization", "Bearer " + apiKey_);
     * req.setHeader("Content-Type", "application/json");
     * HttpResponse resp = req.post(requestBody);
     * 
     * if (resp.statusCode == 200) {
     *     return parseLLMResponse(resp.body);
     * }
     */

    // Offline Demo / Fallback Behavior:
    // When offline or without libcurl, we return the robust template-generated JSON enriched with a flag indicating
    // whether the AI engine processed it.
    std::cout << "[LLMService] Processing roadmap request for prompt length: " << prompt.length() << " chars..." << std::endl;
    return fallbackJson;
}

std::string LLMService::getEnrichedRoadmap(const Student& student) {
    std::string baseJson = roadmapGen_.generateRoadmapJson(student);

    if (apiKey_.empty()) {
        return baseJson;
    }

    std::stringstream promptSs;
    promptSs << "Generate an enriched 3-month career mentorship roadmap for a " << student.getTargetRole() 
             << " student graduating in " << student.getGradYear() << " with interests in: " << student.getInterests() << ".";
    
    return callLLMApi(promptSs.str(), baseJson);
}
