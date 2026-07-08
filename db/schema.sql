-- SkillSphere — Career & Alumni Mentorship Platform Database Schema
-- ACID-compliant relational schema designed for embedded SQLite usage.

PRAGMA foreign_keys = ON;

-- Users table storing common profile fields and authentication credentials
CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL,
    email TEXT UNIQUE NOT NULL,
    password_hash TEXT NOT NULL,
    grad_year INTEGER NOT NULL,
    role TEXT CHECK(role IN ('student', 'alumni')) NOT NULL,
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- Student-specific details (One-to-One with users)
CREATE TABLE IF NOT EXISTS students (
    user_id INTEGER PRIMARY KEY,
    target_role TEXT NOT NULL,
    interests TEXT, -- Comma-separated or JSON list of career interests
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);

-- Alumni-specific details (One-to-One with users)
CREATE TABLE IF NOT EXISTS alumni (
    user_id INTEGER PRIMARY KEY,
    current_company TEXT NOT NULL,
    location TEXT NOT NULL,
    domain TEXT NOT NULL, -- Specialization e.g., Cloud Systems, AI/ML, FinTech
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);

-- Skills table mapping users to their skills and proficiency levels
CREATE TABLE IF NOT EXISTS skills (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    skill_name TEXT NOT NULL,
    proficiency TEXT CHECK(proficiency IN ('Beginner', 'Intermediate', 'Advanced')) NOT NULL,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);

-- Role requirements table used by the AI Roadmap Generator to perform skill-gap diffing
CREATE TABLE IF NOT EXISTS role_requirements (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    role_name TEXT NOT NULL,
    required_skill TEXT NOT NULL,
    min_proficiency TEXT CHECK(min_proficiency IN ('Beginner', 'Intermediate', 'Advanced')) NOT NULL,
    priority_weight INTEGER DEFAULT 1 -- 1: Nice to have, 2: Important, 3: Core/Mandatory
);

-- Placement simulation MCQ question bank
CREATE TABLE IF NOT EXISTS mcq_questions (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    question_text TEXT NOT NULL,
    option_a TEXT NOT NULL,
    option_b TEXT NOT NULL,
    option_c TEXT NOT NULL,
    option_d TEXT NOT NULL,
    correct_option TEXT CHECK(correct_option IN ('A', 'B', 'C', 'D')) NOT NULL,
    category TEXT NOT NULL, -- e.g., C++ OOP, Data Structures, Algorithms, OS
    difficulty TEXT CHECK(difficulty IN ('Easy', 'Medium', 'Hard')) DEFAULT 'Medium'
);

-- MCQ submissions to track student practice history and scores
CREATE TABLE IF NOT EXISTS mcq_submissions (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    score INTEGER NOT NULL,
    total_questions INTEGER NOT NULL,
    time_taken_seconds INTEGER NOT NULL,
    submitted_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);

-- Indexes for performance optimization on common query paths
CREATE INDEX IF NOT EXISTS idx_skills_user_id ON skills(user_id);
CREATE INDEX IF NOT EXISTS idx_users_role ON users(role);
CREATE INDEX IF NOT EXISTS idx_users_email ON users(email);
CREATE INDEX IF NOT EXISTS idx_role_req_role_name ON role_requirements(role_name);
