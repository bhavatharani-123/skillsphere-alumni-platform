// SkillSphere Onboarding JS

document.addEventListener("DOMContentLoaded", () => {
  const userDisplay = document.getElementById("user-display");
  const currentUser = ApiClient.getCurrentUser();
  if (userDisplay && currentUser) {
    userDisplay.textContent = `${currentUser.name} (${currentUser.role})`;
  }

  let skillsList = [
    { name: "C++", proficiency: "Intermediate" },
    { name: "SQL", proficiency: "Intermediate" },
    { name: "Git", proficiency: "Advanced" },
    { name: "REST APIs", proficiency: "Beginner" }
  ];

  const skillsContainer = document.getElementById("skills-container");
  const btnAddSkill = document.getElementById("btn-add-skill");
  const newSkillName = document.getElementById("new-skill-name");
  const newSkillProf = document.getElementById("new-skill-prof");
  const formOnboarding = document.getElementById("form-onboarding");

  function renderSkills() {
    skillsContainer.innerHTML = "";
    skillsList.forEach((sk, idx) => {
      const row = document.createElement("div");
      row.className = "flex justify-between items-center bg-slate-50 border border-slate-200 p-3 rounded-lg";
      
      let badgeClass = "badge-navy";
      if (sk.proficiency === "Advanced") badgeClass = "badge-success";
      if (sk.proficiency === "Intermediate") badgeClass = "badge-match";

      row.innerHTML = `
        <div class="flex items-center gap-3">
          <span class="font-bold text-[#0B1E3F]">${sk.name}</span>
          <span class="badge ${badgeClass} text-xs">${sk.proficiency}</span>
        </div>
        <button type="button" onclick="removeSkill(${idx})" class="text-slate-400 hover:text-red-600 font-bold text-sm">&times; Remove</button>
      `;
      skillsContainer.appendChild(row);
    });
  }

  window.removeSkill = (idx) => {
    skillsList.splice(idx, 1);
    renderSkills();
  };

  if (btnAddSkill) {
    btnAddSkill.addEventListener("click", () => {
      const name = newSkillName.value.trim();
      const prof = newSkillProf.value;
      if (name) {
        skillsList.push({ name, proficiency: prof });
        newSkillName.value = "";
        renderSkills();
      }
    });
  }

  if (formOnboarding) {
    formOnboarding.addEventListener("submit", (e) => {
      e.preventDefault();
      const targetRole = document.getElementById("ob-target-role").value;
      const interests = document.getElementById("ob-interests").value;
      const name = document.getElementById("ob-name").value;
      
      const updatedUser = {
        ...currentUser,
        name,
        targetRole,
        interests,
        skills: skillsList
      };
      ApiClient.setCurrentUser(updatedUser);
      
      // Navigate to mentorship matcher dashboard
      window.location.href = "alumni-dashboard.html";
    });
  }

  renderSkills();
});
