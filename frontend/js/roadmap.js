// SkillSphere Roadmap Timeline JS

document.addEventListener("DOMContentLoaded", async () => {
  const userDisplay = document.getElementById("user-display");
  const currentUser = ApiClient.getCurrentUser();
  if (userDisplay && currentUser) {
    userDisplay.textContent = `${currentUser.name} (${currentUser.role})`;
  }

  const selectRole = document.getElementById("select-role");
  const btnGenerate = document.getElementById("btn-generate");
  const timelineContainer = document.getElementById("timeline-container");
  const roleSubtitle = document.getElementById("role-subtitle");

  // Sync initial select value
  if (selectRole && currentUser.targetRole) {
    for (let i = 0; i < selectRole.options.length; i++) {
      if (selectRole.options[i].value.toLowerCase() === currentUser.targetRole.toLowerCase()) {
        selectRole.selectedIndex = i;
        break;
      }
    }
  }

  function renderTimeline(data) {
    if (!timelineContainer) return;
    timelineContainer.innerHTML = "";

    const milestones = data.milestones || [];
    if (roleSubtitle) roleSubtitle.textContent = `Target: ${data.role || "Backend Developer"}`;

    if (milestones.length === 0) {
      timelineContainer.innerHTML = `<div class="p-8 text-center text-slate-500 font-medium">No roadmap generated.</div>`;
      return;
    }

    milestones.forEach((m) => {
      const item = document.createElement("div");
      item.className = "timeline-item animate-fade-in";

      item.innerHTML = `
        <div class="timeline-marker"></div>
        <div class="card bg-white border border-slate-200 p-6 space-y-4 shadow-sm hover:shadow-md transition-shadow">
          <div class="flex justify-between items-start">
            <div>
              <span class="text-xs font-bold text-[#0E7C86] uppercase tracking-wider">Month ${m.month} Milestone</span>
              <h3 class="text-xl font-bold text-[#0B1E3F] mt-0.5">${m.title}</h3>
            </div>
            <span class="badge badge-navy text-xs">Skill Gap Closure</span>
          </div>

          <p class="text-sm text-slate-600 leading-relaxed">${m.description}</p>

          <!-- Focus Skills Tags -->
          <div class="space-y-1.5 pt-2 border-t border-slate-100">
            <div class="text-xs font-semibold text-slate-700">Target Focus Areas:</div>
            <div class="flex flex-wrap gap-2">
              ${(m.focusSkills || []).map(sk => `<span class="badge badge-match text-xs font-medium">${sk}</span>`).join("")}
            </div>
          </div>

          <!-- Action Items Checklist -->
          <div class="space-y-2 pt-2">
            <div class="text-xs font-semibold text-slate-700">Actionable Execution Checklist:</div>
            <div class="space-y-1.5">
              ${(m.actionItems || []).map((act, idx) => `
                <label class="flex items-start gap-2.5 text-sm text-slate-700 cursor-pointer p-1.5 rounded hover:bg-slate-50 transition-colors">
                  <input type="checkbox" class="mt-0.5 rounded text-[#0E7C86] focus:ring-[#0E7C86]">
                  <span>${act}</span>
                </label>
              `).join("")}
            </div>
          </div>
        </div>
      `;
      timelineContainer.appendChild(item);
    });
  }

  async function fetchAndRenderRoadmap() {
    if (!timelineContainer) return;
    timelineContainer.innerHTML = `<div class="p-8 text-center text-slate-500 font-medium">Executing algorithmic skill gap diffing in C++ engine...</div>`;

    const targetRole = selectRole ? selectRole.value : "Backend Developer";

    try {
      const res = await ApiClient.generateRoadmap(targetRole);
      if (res) {
        renderTimeline(res);
      }
    } catch (err) {
      console.error("Roadmap error:", err);
      timelineContainer.innerHTML = `<div class="card p-8 text-center text-red-600 font-medium">Failed to fetch roadmap from backend server. Make sure skillsphere_server is running.</div>`;
    }
  }

  if (btnGenerate) btnGenerate.addEventListener("click", fetchAndRenderRoadmap);
  if (selectRole) selectRole.addEventListener("change", fetchAndRenderRoadmap);

  fetchAndRenderRoadmap();
});
