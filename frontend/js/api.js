// SkillSphere — Unified Fetch API Client Wrapper
// Handles authentication headers, JSON serialization, and backend communication.

const API_BASE_URL = window.location.origin.includes("localhost") || window.location.origin.includes("127.0.0.1")
  ? `${window.location.origin}/api`
  : "http://localhost:18080/api";

const ApiClient = {
  getToken() {
    return localStorage.getItem("skillsphere_token") || "";
  },

  setToken(token) {
    if (token) {
      localStorage.setItem("skillsphere_token", token);
    } else {
      localStorage.removeItem("skillsphere_token");
    }
  },

  getCurrentUser() {
    const usr = localStorage.getItem("skillsphere_user");
    return usr ? JSON.parse(usr) : { id: 1, name: "Alex Mercer (Demo Student)", role: "student" };
  },

  setCurrentUser(userObj) {
    localStorage.setItem("skillsphere_user", JSON.stringify(userObj));
  },

  logout() {
    localStorage.removeItem("skillsphere_token");
    localStorage.removeItem("skillsphere_user");
    window.location.href = "index.html";
  },

  async request(endpoint, options = {}) {
    const headers = {
      "Content-Type": "application/json",
      ...(options.headers || {})
    };

    const token = this.getToken();
    if (token) {
      headers["Authorization"] = `Bearer ${token}`;
    }

    const config = {
      ...options,
      headers
    };

    try {
      const response = await fetch(`${API_BASE_URL}${endpoint}`, config);
      
      // If content length is 0 or 204 no content
      if (response.status === 204) return null;
      
      const data = await response.json();
      if (!response.ok) {
        throw new Error(data.message || data.error || `HTTP error! Status: ${response.status}`);
      }
      return data;
    } catch (error) {
      console.error(`[API Client Error on ${endpoint}]:`, error);
      throw error;
    }
  },

  // Authentication
  async signup(payload) {
    const data = await this.request("/signup", {
      method: "POST",
      body: JSON.stringify(payload)
    });
    if (data && data.success) {
      this.setToken(data.token);
      this.setCurrentUser({ id: data.userId, name: data.name, role: data.role, email: data.email });
    }
    return data;
  },

  async login(email, password) {
    const data = await this.request("/login", {
      method: "POST",
      body: JSON.stringify({ email, password })
    });
    if (data && data.success) {
      this.setToken(data.token);
      this.setCurrentUser({ id: data.userId, name: data.name, role: data.role, email: data.email });
    }
    return data;
  },

  // Profiles
  async getStudent(id = null) {
    const targetId = id || this.getCurrentUser().id || 1;
    return await this.request(`/students/${targetId}`);
  },

  async getAllAlumni() {
    return await this.request("/alumni");
  },

  // Mentorship Matching
  async matchMentors(filterParams = {}) {
    const user = this.getCurrentUser();
    const payload = {
      studentId: user.id || 1,
      ...filterParams
    };
    return await this.request("/match", {
      method: "POST",
      body: JSON.stringify(payload)
    });
  },

  // AI Roadmap Generator
  async generateRoadmap(targetRole = null) {
    const user = this.getCurrentUser();
    const payload = {
      studentId: user.id || 1,
      targetRole: targetRole || ""
    };
    return await this.request("/roadmap", {
      method: "POST",
      body: JSON.stringify(payload)
    });
  },

  // Placement Simulation
  async getSimulationQuestions() {
    return await this.request("/simulation/questions");
  },

  async submitSimulation(answers, timeTakenSeconds) {
    const user = this.getCurrentUser();
    const payload = {
      studentId: user.id || 1,
      answers,
      timeTaken: timeTakenSeconds
    };
    return await this.request("/simulation/submit", {
      method: "POST",
      body: JSON.stringify(payload)
    });
  },

  // Stretch Goal: Server-side C++ compilation sandbox
  async runCppCode(codeString) {
    return await this.request("/simulation/run_code", {
      method: "POST",
      body: JSON.stringify({ code: codeString })
    });
  }
};

window.ApiClient = ApiClient;
