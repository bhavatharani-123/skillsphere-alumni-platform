// SkillSphere Authentication & Modal Handler

document.addEventListener("DOMContentLoaded", () => {
  const modalOverlay = document.getElementById("modal-overlay");
  const btnOpenLogin = document.getElementById("btn-open-login");
  const btnOpenSignup = document.getElementById("btn-open-signup");
  const btnCloseModal = document.getElementById("btn-close-modal");

  const formLogin = document.getElementById("form-login");
  const formSignup = document.getElementById("form-signup");
  const modalTitle = document.getElementById("modal-title");

  const linkSwitchSignup = document.getElementById("link-switch-signup");
  const linkSwitchLogin = document.getElementById("link-switch-login");

  const signupRole = document.getElementById("signup-role");
  const fieldsStudent = document.getElementById("fields-student");
  const fieldsAlumni = document.getElementById("fields-alumni");

  function openModal(mode = "login") {
    modalOverlay.classList.add("active");
    if (mode === "login") {
      modalTitle.textContent = "Sign In to SkillSphere";
      formLogin.classList.remove("hidden");
      formSignup.classList.add("hidden");
    } else {
      modalTitle.textContent = "Create SkillSphere Profile";
      formSignup.classList.remove("hidden");
      formLogin.classList.add("hidden");
    }
  }

  function closeModal() {
    modalOverlay.classList.remove("active");
  }

  if (btnOpenLogin) btnOpenLogin.addEventListener("click", () => openModal("login"));
  if (btnOpenSignup) btnOpenSignup.addEventListener("click", () => openModal("signup"));
  if (btnCloseModal) btnCloseModal.addEventListener("click", closeModal);
  
  if (modalOverlay) {
    modalOverlay.addEventListener("click", (e) => {
      if (e.target === modalOverlay) closeModal();
    });
  }

  if (linkSwitchSignup) {
    linkSwitchSignup.addEventListener("click", (e) => {
      e.preventDefault();
      openModal("signup");
    });
  }

  if (linkSwitchLogin) {
    linkSwitchLogin.addEventListener("click", (e) => {
      e.preventDefault();
      openModal("login");
    });
  }

  if (signupRole) {
    signupRole.addEventListener("change", () => {
      if (signupRole.value === "student") {
        fieldsStudent.classList.remove("hidden");
        fieldsAlumni.classList.add("hidden");
      } else {
        fieldsStudent.classList.add("hidden");
        fieldsAlumni.classList.remove("hidden");
      }
    });
  }

  // Handle Login Submission
  if (formLogin) {
    formLogin.addEventListener("submit", async (e) => {
      e.preventDefault();
      const email = document.getElementById("login-email").value.trim();
      const password = document.getElementById("login-password").value.trim();
      const errorDiv = document.getElementById("login-error");
      errorDiv.classList.add("hidden");

      try {
        const res = await ApiClient.login(email, password);
        if (res.success) {
          window.location.href = res.role === "alumni" ? "alumni-dashboard.html" : "alumni-dashboard.html";
        }
      } catch (err) {
        errorDiv.textContent = err.message || "Invalid credentials. Try demo student@skillsphere.edu / password123";
        errorDiv.classList.remove("hidden");
      }
    });
  }

  // Handle Signup Submission
  if (formSignup) {
    formSignup.addEventListener("submit", async (e) => {
      e.preventDefault();
      const name = document.getElementById("signup-name").value.trim();
      const email = document.getElementById("signup-email").value.trim();
      const password = document.getElementById("signup-password").value.trim();
      const gradYear = parseInt(document.getElementById("signup-grad-year").value, 10);
      const role = signupRole.value;
      const errorDiv = document.getElementById("signup-error");
      errorDiv.classList.add("hidden");

      let extra1 = "", extra2 = "", extra3 = "";
      if (role === "student") {
        extra1 = document.getElementById("signup-target-role").value.trim() || "Backend Developer";
        extra2 = document.getElementById("signup-interests").value.trim() || "Cloud Systems, AI";
      } else {
        extra1 = document.getElementById("signup-company").value.trim() || "Google";
        extra2 = document.getElementById("signup-location").value.trim() || "Remote";
        extra3 = document.getElementById("signup-domain").value.trim() || "Distributed Systems";
      }

      try {
        const res = await ApiClient.signup({
          name, email, password, gradYear, role,
          extraField1: extra1, extraField2: extra2, extraField3: extra3
        });
        if (res.success) {
          window.location.href = "onboarding.html";
        }
      } catch (err) {
        errorDiv.textContent = err.message || "Error creating account.";
        errorDiv.classList.remove("hidden");
      }
    });
  }
});
