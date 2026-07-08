// SkillSphere Mentorship Matcher & Chart.js Controller

document.addEventListener("DOMContentLoaded", async () => {
  const userDisplay = document.getElementById("user-display");
  const currentUser = ApiClient.getCurrentUser();
  if (userDisplay && currentUser) {
    userDisplay.textContent = `${currentUser.name} (${currentUser.role})`;
  }

  const mentorsList = document.getElementById("mentors-list");
  const statMentorsCount = document.getElementById("stat-mentors-count");
  const statTopScore = document.getElementById("stat-top-score");
  const statTargetRole = document.getElementById("stat-target-role");
  const matchCountBadge = document.getElementById("match-count-badge");

  const filterCompany = document.getElementById("filter-company");
  const filterLocation = document.getElementById("filter-location");
  const filterDomain = document.getElementById("filter-domain");
  const selectAlgorithm = document.getElementById("select-algorithm");
  const btnApplyFilters = document.getElementById("btn-apply-filters");
  const btnResetFilters = document.getElementById("btn-reset-filters");

  let radarChartInstance = null;
  let barChartInstance = null;

  // Initialize Chart.js Radar Chart
  function initRadarChart(studentSkills = []) {
    const ctx = document.getElementById("chart-radar");
    if (!ctx) return;

    if (radarChartInstance) radarChartInstance.destroy();

    const labels = ["C++", "SQL", "REST APIs", "System Design", "Git", "Linux"];
    const studentData = [2, 2, 1, 1, 3, 1]; // defaults
    const industryData = [3, 3, 2, 2, 2, 2]; // target benchmarks

    // Map actual student skills if available
    if (studentSkills.length > 0) {
      labels.forEach((lbl, idx) => {
        const found = studentSkills.find(s => s.name.toLowerCase() === lbl.toLowerCase());
        if (found) {
          if (found.proficiency === "Advanced") studentData[idx] = 3;
          else if (found.proficiency === "Intermediate") studentData[idx] = 2;
          else studentData[idx] = 1;
        }
      });
    }

    radarChartInstance = new Chart(ctx, {
      type: "radar",
      data: {
        labels: labels,
        datasets: [
          {
            label: "Your Stack",
            data: studentData,
            backgroundColor: "rgba(14, 124, 134, 0.2)",
            borderColor: "#0E7C86",
            pointBackgroundColor: "#0E7C86",
            borderWidth: 2
          },
          {
            label: "Industry Target",
            data: industryData,
            backgroundColor: "rgba(11, 30, 63, 0.1)",
            borderColor: "#0B1E3F",
            pointBackgroundColor: "#0B1E3F",
            borderWidth: 1.5,
            borderDash: [4, 4]
          }
        ]
      },
      options: {
        responsive: true,
        maintainAspectRatio: false,
        scales: {
          r: {
            min: 0,
            max: 3,
            ticks: { stepSize: 1, display: false },
            pointLabels: { font: { size: 11, family: "Inter" }, color: "#1E293B" }
          }
        },
        plugins: {
          legend: { position: "bottom", labels: { boxWidth: 12, font: { size: 11 } } }
        }
      }
    });
  }

  // Initialize Chart.js Bar Chart
  function initBarChart(mentors = []) {
    const ctx = document.getElementById("chart-bar");
    if (!ctx) return;

    if (barChartInstance) barChartInstance.destroy();

    const domainCounts = {};
    mentors.forEach(m => {
      const dom = m.alumni?.domain || "Other";
      domainCounts[dom] = (domainCounts[dom] || 0) + 1;
    });

    const labels = Object.keys(domainCounts);
    const data = Object.values(domainCounts);

    barChartInstance = new Chart(ctx, {
      type: "bar",
      data: {
        labels: labels.length ? labels : ["Cloud", "AI/ML", "FinTech", "Distributed", "SaaS"],
        datasets: [{
          label: "Mentors per Domain",
          data: data.length ? data : [3, 2, 3, 4, 3],
          backgroundColor: "#0B1E3F",
          hoverBackgroundColor: "#0E7C86",
          borderRadius: 6
        }]
      },
      options: {
        responsive: true,
        maintainAspectRatio: false,
        scales: {
          y: { beginAtZero: true, ticks: { stepSize: 1 } },
          x: { ticks: { font: { size: 10 } } }
        },
        plugins: {
          legend: { display: false }
        }
      }
    });
  }

  // Render Mentor Cards
  function renderMentors(rankedMatches = []) {
    if (!mentorsList) return;
    mentorsList.innerHTML = "";

    if (rankedMatches.length === 0) {
      mentorsList.innerHTML = `
        <div class="card p-8 text-center text-slate-500 space-y-2">
          <div class="text-lg font-bold text-[#0B1E3F]">No mentors found matching criteria</div>
          <p class="text-sm">Try broadening your company, location, or domain filters.</p>
        </div>
      `;
      if (matchCountBadge) matchCountBadge.textContent = "0 Mentors";
      return;
    }

    if (matchCountBadge) matchCountBadge.textContent = `Showing ${rankedMatches.length} Mentors`;
    if (statMentorsCount) statMentorsCount.textContent = rankedMatches.length;
    
    // Set top score
    if (statTopScore && rankedMatches[0]) {
      statTopScore.textContent = `${Math.round(rankedMatches[0].score)}%`;
    }

    rankedMatches.forEach(match => {
      const alm = match.alumni;
      const card = document.createElement("div");
      card.className = "card space-y-4 hover:border-[#0E7C86] transition-colors";
      
      let badgeStyle = "badge-success";
      if (match.score < 60) badgeStyle = "badge-match";
      if (match.score < 45) badgeStyle = "badge-navy";

      const initials = alm.name ? alm.name.split(" ").map(w => w[0]).join("").substring(0, 2) : "AM";

      card.innerHTML = `
        <div class="flex flex-col sm:flex-row justify-between items-start sm:items-center gap-3 border-b border-slate-100 pb-3">
          <div class="flex items-center gap-3">
            <div class="w-12 h-12 rounded-full bg-[#0B1E3F] text-white font-bold flex items-center justify-center text-base shadow">
              ${initials}
            </div>
            <div>
              <h3 class="text-lg font-bold text-[#0B1E3F]">${alm.name}</h3>
              <p class="text-xs text-[#64748B] font-medium">Senior Engineer @ <strong class="text-[#0E7C86] font-semibold">${alm.currentCompany}</strong> • ${alm.location}</p>
            </div>
          </div>
          <div class="flex items-center gap-2 self-end sm:self-auto">
            <span class="badge badge-navy text-xs">${alm.domain}</span>
            <span class="badge ${badgeStyle} text-sm px-3 py-1 font-bold shadow-sm">${Math.round(match.score)}% Match</span>
          </div>
        </div>

        <!-- Algorithmic Overlap Explanation Box -->
        <div class="bg-slate-50 border border-slate-200 rounded-lg p-3 text-xs text-slate-700 space-y-1">
          <div class="font-semibold text-[#0B1E3F] flex items-center gap-1">
            <svg class="w-3.5 h-3.5 text-[#0E7C86]" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M13 16h-1v-4h-1m1-4h.01M21 12a9 9 0 11-18 0 9 9 0 0118 0z"/></svg>
            C++ Strategy Explanation:
          </div>
          <p class="italic">${match.explanation}</p>
        </div>

        <div class="flex flex-wrap justify-between items-center gap-3 pt-1">
          <div class="flex flex-wrap gap-1.5">
            ${(alm.skills || []).map(sk => `<span class="badge bg-slate-100 text-slate-600 text-[11px] font-normal">${sk.name}</span>`).join("")}
          </div>
          <button onclick="openBookingModal('${alm.name}')" class="btn-primary text-xs px-4 py-2 self-end sm:self-auto">
            Request Mentorship Session &rarr;
          </button>
        </div>
      `;
      mentorsList.appendChild(card);
    });
  }

  async function fetchAndRenderMatches() {
    mentorsList.innerHTML = `<div class="p-8 text-center text-slate-500 font-medium">Calculating ranked scores via C++ MatchEngine...</div>`;
    
    const params = {
      company: filterCompany.value.trim(),
      location: filterLocation.value.trim(),
      domain: filterDomain.value,
      algorithm: selectAlgorithm.value
    };

    try {
      const res = await ApiClient.matchMentors(params);
      if (res && res.matches) {
        renderMentors(res.matches);
        initBarChart(res.matches);
      } else {
        renderMentors([]);
      }
    } catch (err) {
      console.error("Match error:", err);
      mentorsList.innerHTML = `<div class="card p-8 text-center text-red-600 font-medium">Failed to connect to backend server. Make sure skillsphere_server is running on port 18080.</div>`;
    }
  }

  // Load student profile for radar chart and target role display
  try {
    const student = await ApiClient.getStudent();
    if (student) {
      if (statTargetRole) statTargetRole.textContent = student.targetRole || "Backend Dev";
      initRadarChart(student.skills || []);
    } else {
      initRadarChart([]);
    }
  } catch (err) {
    initRadarChart([]);
  }

  if (btnApplyFilters) btnApplyFilters.addEventListener("click", fetchAndRenderMatches);
  if (selectAlgorithm) selectAlgorithm.addEventListener("change", fetchAndRenderMatches);
  
  if (btnResetFilters) {
    btnResetFilters.addEventListener("click", () => {
      filterCompany.value = "";
      filterLocation.value = "";
      filterDomain.value = "";
      selectAlgorithm.value = "skill";
      fetchAndRenderMatches();
    });
  }

  // Booking Modal Handlers
  const modalBooking = document.getElementById("modal-booking");
  const bookingMentorName = document.getElementById("booking-mentor-name");

  window.openBookingModal = (mentorName) => {
    if (bookingMentorName) bookingMentorName.textContent = `Mentor: ${mentorName}`;
    if (modalBooking) modalBooking.classList.add("active");
  };

  window.closeBookingModal = () => {
    if (modalBooking) modalBooking.classList.remove("active");
  };

  window.confirmBooking = () => {
    alert("Mentorship session request submitted successfully! Your assigned mentor will review your profile and reply via email within 24 hours.");
    closeBookingModal();
  };

  // Initial fetch
  fetchAndRenderMatches();
});
