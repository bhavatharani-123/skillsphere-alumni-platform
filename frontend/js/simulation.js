// SkillSphere Placement Simulator & Sandbox Controller

document.addEventListener("DOMContentLoaded", async () => {
  const userDisplay = document.getElementById("user-display");
  const currentUser = ApiClient.getCurrentUser();
  if (userDisplay && currentUser) {
    userDisplay.textContent = `${currentUser.name} (${currentUser.role})`;
  }

  // Tab navigation
  const tabBtnMcq = document.getElementById("tab-btn-mcq");
  const tabBtnSandbox = document.getElementById("tab-btn-sandbox");
  const tabSectionMcq = document.getElementById("tab-section-mcq");
  const tabSectionSandbox = document.getElementById("tab-section-sandbox");

  if (tabBtnMcq && tabBtnSandbox) {
    tabBtnMcq.addEventListener("click", () => {
      tabBtnMcq.className = "btn-teal px-6 py-2 text-sm font-bold shadow";
      tabBtnSandbox.className = "btn-secondary text-white border-white/40 hover:bg-white/10 px-6 py-2 text-sm font-bold";
      tabSectionMcq.classList.remove("hidden");
      tabSectionSandbox.classList.add("hidden");
    });

    tabBtnSandbox.addEventListener("click", () => {
      tabBtnSandbox.className = "btn-teal px-6 py-2 text-sm font-bold shadow";
      tabBtnMcq.className = "btn-secondary text-white border-white/40 hover:bg-white/10 px-6 py-2 text-sm font-bold";
      tabSectionSandbox.classList.remove("hidden");
      tabSectionMcq.classList.add("hidden");
    });
  }

  // MCQ Timer & State
  let timeRemainingSeconds = 900; // 15 mins
  let timerInterval = null;
  let currentQuestions = [];
  let userAnswers = {};

  const timerDisplay = document.getElementById("timer-display");
  const mcqContainer = document.getElementById("mcq-questions-container");
  const btnRestartMcq = document.getElementById("btn-restart-mcq");
  const btnSubmitMcq = document.getElementById("btn-submit-mcq");
  const mcqResultsPanel = document.getElementById("mcq-results-panel");
  const scoreDisplay = document.getElementById("score-display");
  const scorePercentage = document.getElementById("score-percentage");
  const feedbackList = document.getElementById("feedback-list");

  function startTimer() {
    if (timerInterval) clearInterval(timerInterval);
    timeRemainingSeconds = 900;
    updateTimerDisplay();

    timerInterval = setInterval(() => {
      timeRemainingSeconds--;
      if (timeRemainingSeconds <= 0) {
        clearInterval(timerInterval);
        submitMcqAssessment();
      } else {
        updateTimerDisplay();
      }
    }, 1000);
  }

  function updateTimerDisplay() {
    if (!timerDisplay) return;
    const mins = Math.floor(timeRemainingSeconds / 60);
    const secs = timeRemainingSeconds % 60;
    timerDisplay.textContent = `${mins.toString().padStart(2, "0")}:${secs.toString().padStart(2, "0")}`;
  }

  function renderQuestions(questions = []) {
    if (!mcqContainer) return;
    mcqContainer.innerHTML = "";
    currentQuestions = questions;
    userAnswers = {};

    if (questions.length === 0) {
      mcqContainer.innerHTML = `<div class="p-8 text-center text-slate-500 font-medium">No questions loaded. Make sure backend server is running.</div>`;
      return;
    }

    questions.forEach((q, idx) => {
      const card = document.createElement("div");
      card.className = "card space-y-4";
      
      let badgeClass = "badge-navy";
      if (q.difficulty === "Hard") badgeClass = "badge-alert";
      if (q.difficulty === "Medium") badgeClass = "badge-match";

      card.innerHTML = `
        <div class="flex justify-between items-start border-b border-slate-100 pb-3">
          <span class="font-bold text-[#0B1E3F] text-base">Question ${idx + 1}. ${q.text}</span>
          <div class="flex gap-2">
            <span class="badge ${badgeClass} text-xs">${q.difficulty}</span>
            <span class="badge bg-slate-100 text-slate-600 text-xs">${q.category}</span>
          </div>
        </div>

        <div class="grid grid-cols-1 md:grid-cols-2 gap-3 pt-1">
          ${["A", "B", "C", "D"].map(opt => `
            <label class="flex items-center gap-3 p-3 rounded-lg border border-slate-200 hover:bg-slate-50 cursor-pointer transition-colors text-sm text-slate-700">
              <input type="radio" name="q-${q.id}" value="${opt}" onchange="selectAnswer(${q.id}, '${opt}')" class="text-[#0E7C86] focus:ring-[#0E7C86]">
              <span><strong class="text-[#0B1E3F] mr-1">${opt})</strong> ${q["option" + opt]}</span>
            </label>
          `).join("")}
        </div>
      `;
      mcqContainer.appendChild(card);
    });

    if (mcqResultsPanel) mcqResultsPanel.classList.add("hidden");
    startTimer();
  }

  window.selectAnswer = (qId, option) => {
    userAnswers[qId] = option;
  };

  async function submitMcqAssessment() {
    if (timerInterval) clearInterval(timerInterval);
    if (btnSubmitMcq) {
      btnSubmitMcq.disabled = true;
      btnSubmitMcq.textContent = "Grading Assessment...";
    }

    const answersPayload = Object.keys(userAnswers).map(qId => ({
      questionId: parseInt(qId, 10),
      selected: userAnswers[qId]
    }));

    const timeTaken = 900 - timeRemainingSeconds;

    try {
      const res = await ApiClient.submitSimulation(answersPayload, timeTaken);
      if (res && mcqResultsPanel) {
        mcqResultsPanel.classList.remove("hidden");
        if (scoreDisplay) scoreDisplay.textContent = `${res.score} / ${res.total}`;
        if (scorePercentage) {
          scorePercentage.textContent = `${res.percentage}% Proficiency Score`;
          scorePercentage.className = res.percentage >= 70 ? "text-xs font-semibold text-[#16A34A]" : "text-xs font-semibold text-[#D97706]";
        }

        if (feedbackList) {
          if (res.feedback && res.feedback.length > 0) {
            feedbackList.innerHTML = res.feedback.map(f => `
              <div class="p-3 bg-red-50 border border-red-200 rounded-lg text-red-800 flex items-start gap-2">
                <span class="font-bold">&bull;</span>
                <span>${f}</span>
              </div>
            `).join("");
          } else {
            feedbackList.innerHTML = `<div class="p-3 bg-green-50 border border-green-200 rounded-lg text-green-800 font-semibold">Perfect score! No incorrect answers to review.</div>`;
          }
        }
        // Scroll to results
        mcqResultsPanel.scrollIntoView({ behavior: "smooth" });
      }
    } catch (err) {
      alert("Error submitting assessment to backend: " + err.message);
    } finally {
      if (btnSubmitMcq) {
        btnSubmitMcq.disabled = false;
        btnSubmitMcq.textContent = "Submit Assessment &rarr;";
      }
    }
  }

  async function fetchQuestions() {
    if (!mcqContainer) return;
    mcqContainer.innerHTML = `<div class="p-8 text-center text-slate-500 font-medium">Loading random MCQ bank from C++ SQLite database...</div>`;
    try {
      const res = await ApiClient.getSimulationQuestions();
      if (res && res.questions) {
        renderQuestions(res.questions);
      }
    } catch (err) {
      console.error("MCQ error:", err);
      mcqContainer.innerHTML = `<div class="card p-8 text-center text-red-600 font-medium">Failed to fetch questions from server. Ensure skillsphere_server is running.</div>`;
    }
  }

  if (btnRestartMcq) btnRestartMcq.addEventListener("click", fetchQuestions);
  if (btnSubmitMcq) btnSubmitMcq.addEventListener("click", submitMcqAssessment);

  // --- C++ CODE SANDBOX (STRETCH GOAL) ---
  const sandboxEditor = document.getElementById("sandbox-editor");
  const btnRunCode = document.getElementById("btn-run-code");
  const btnResetCode = document.getElementById("btn-reset-code");
  const sandboxOutput = document.getElementById("sandbox-output");
  const sandboxStatusBadge = document.getElementById("sandbox-status-badge");

  const defaultCode = `#include <iostream>
#include <string>

class Greeter {
private:
    std::string target;
public:
    explicit Greeter(const std::string& name) : target(name) {}
    void sayHello() const {
        std::cout << "Hello, " << target << "!" << std::endl;
    }
};

int main() {
    // OOP Encapsulation demonstration for interview evaluation
    Greeter greeter("SkillSphere");
    greeter.sayHello();
    return 0;
}`;

  if (btnResetCode && sandboxEditor) {
    btnResetCode.addEventListener("click", () => {
      sandboxEditor.value = defaultCode;
      if (sandboxOutput) sandboxOutput.textContent = "// Terminal reset.";
      if (sandboxStatusBadge) {
        sandboxStatusBadge.textContent = "Ready";
        sandboxStatusBadge.className = "badge badge-navy text-[10px]";
      }
    });
  }

  if (btnRunCode && sandboxEditor) {
    btnRunCode.addEventListener("click", async () => {
      const code = sandboxEditor.value;
      if (!code.trim()) return;

      if (btnRunCode) {
        btnRunCode.disabled = true;
        btnRunCode.innerHTML = `<svg class="animate-spin h-4 w-4 mr-2" viewBox="0 0 24 24"><circle class="opacity-25" cx="12" cy="12" r="10" stroke="currentColor" stroke-width="4" fill="none"></circle><path class="opacity-75" fill="currentColor" d="M4 12a8 8 0 018-8v8H4z"></path></svg> Compiling in C++ Sandbox...`;
      }
      if (sandboxStatusBadge) {
        sandboxStatusBadge.textContent = "Compiling...";
        sandboxStatusBadge.className = "badge badge-alert text-[10px]";
      }
      if (sandboxOutput) {
        sandboxOutput.textContent = "// Initiating server-side compiler pipeline (g++ -O0)...\n// Checking AST and syntax rules...";
      }

      try {
        const res = await ApiClient.runCppCode(code);
        if (res) {
          if (sandboxOutput) sandboxOutput.textContent = res.output || "No console output returned.";
          if (sandboxStatusBadge) {
            if (res.testPassed) {
              sandboxStatusBadge.textContent = "Test Case PASSED";
              sandboxStatusBadge.className = "badge badge-success text-[10px]";
            } else if (res.syntaxOk) {
              sandboxStatusBadge.textContent = "Syntax OK (Output Mismatch)";
              sandboxStatusBadge.className = "badge badge-match text-[10px]";
            } else {
              sandboxStatusBadge.textContent = "Compilation Error";
              sandboxStatusBadge.className = "badge badge-alert text-[10px]";
            }
          }
        }
      } catch (err) {
        if (sandboxOutput) sandboxOutput.textContent = `[Sandbox Execution Error]\n${err.message}`;
        if (sandboxStatusBadge) {
          sandboxStatusBadge.textContent = "Error";
          sandboxStatusBadge.className = "badge badge-alert text-[10px]";
        }
      } finally {
        if (btnRunCode) {
          btnRunCode.disabled = false;
          btnRunCode.innerHTML = `<svg class="w-4 h-4 mr-2" fill="currentColor" viewBox="0 0 20 20"><path fill-rule="evenodd" d="M10 18a8 8 0 100-16 8 8 0 000 16zM9.555 7.168A1 1 0 008 8v4a1 1 0 001.555.832l3-2a1 1 0 000-1.664l-3-2z" clip-rule="evenodd"/></svg> Compile & Run Server-Side &rarr;`;
        }
      }
    });
  }

  // Initial load
  fetchQuestions();
});
