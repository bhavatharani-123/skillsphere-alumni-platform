-- SkillSphere Seed Data
-- Default password for all seed accounts is "password123"
-- SHA-256("password123") = ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f

-- 1. Seed Users (1 Student + 15 Alumni)
INSERT INTO users (id, name, email, password_hash, grad_year, role) VALUES
(1, 'Alex Mercer (Demo Student)', 'student@skillsphere.edu', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2026, 'student'),
(2, 'Dr. Samantha Vance', 'samantha.vance@google.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2018, 'alumni'),
(3, 'Marcus Thorne', 'marcus.t@microsoft.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2019, 'alumni'),
(4, 'Priya Patel', 'priya.p@amazon.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2020, 'alumni'),
(5, 'Lucas Chen', 'lucas.chen@stripe.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2017, 'alumni'),
(6, 'Elena Rostova', 'elena.r@atlassian.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2021, 'alumni'),
(7, 'David Kim', 'david.kim@apple.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2016, 'alumni'),
(8, 'Ananya Sharma', 'ananya.s@oracle.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2018, 'alumni'),
(9, 'James Wilson', 'jwilson@netflix.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2015, 'alumni'),
(10, 'Sophia Martinez', 'sophia.m@meta.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2020, 'alumni'),
(11, 'Liam O''Connor', 'liam.o@adobe.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2017, 'alumni'),
(12, 'Zheng Wei', 'zheng.wei@nvidia.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2019, 'alumni'),
(13, 'Amara Okafor', 'amara.o@uber.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2021, 'alumni'),
(14, 'Vikram Gupta', 'vgupta@bloomberg.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2016, 'alumni'),
(15, 'Chloe Bennett', 'chloe.b@cloudflare.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2018, 'alumni'),
(16, 'Daniel Tanaka', 'dtanaka@palantir.com', 'ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f', 2020, 'alumni');

-- 2. Seed Student Details
INSERT INTO students (user_id, target_role, interests) VALUES
(1, 'Backend Developer', 'Cloud Computing, High-Performance Systems, Distributed Systems, Open Source');

-- 3. Seed Alumni Details (15 profiles)
INSERT INTO alumni (user_id, current_company, location, domain) VALUES
(2, 'Google', 'Mountain View, CA', 'Cloud Systems'),
(3, 'Microsoft', 'Seattle, WA', 'Artificial Intelligence'),
(4, 'Amazon', 'Bangalore, India', 'Distributed Systems'),
(5, 'Stripe', 'San Francisco, CA', 'FinTech'),
(6, 'Atlassian', 'Sydney, Australia', 'Enterprise SaaS'),
(7, 'Apple', 'Cupertino, CA', 'Mobile Systems'),
(8, 'Oracle', 'Redwood City, CA', 'Database Systems'),
(9, 'Netflix', 'Los Gatos, CA', 'Cloud Infrastructure'),
(10, 'Meta', 'Menlo Park, CA', 'Artificial Intelligence'),
(11, 'Adobe', 'San Jose, CA', 'High-Performance Computing'),
(12, 'NVIDIA', 'Santa Clara, CA', 'Systems Engineering'),
(13, 'Uber', 'San Francisco, CA', 'Distributed Systems'),
(14, 'Bloomberg', 'New York, NY', 'FinTech'),
(15, 'Cloudflare', 'Austin, TX', 'Cybersecurity'),
(16, 'Palantir', 'Denver, CO', 'Big Data & Analytics');

-- 4. Seed Skills
-- Student Skills
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(1, 'C++', 'Intermediate'),
(1, 'SQL', 'Intermediate'),
(1, 'Git', 'Advanced'),
(1, 'Python', 'Beginner');

-- Alumni 2 (Google - Cloud Systems)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(2, 'C++', 'Advanced'),
(2, 'Distributed Systems', 'Advanced'),
(2, 'Linux', 'Advanced'),
(2, 'SQL', 'Advanced'),
(2, 'REST APIs', 'Advanced'),
(2, 'Docker', 'Intermediate');

-- Alumni 3 (Microsoft - AI/ML)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(3, 'Python', 'Advanced'),
(3, 'C++', 'Advanced'),
(3, 'PyTorch', 'Advanced'),
(3, 'Linear Algebra', 'Advanced'),
(3, 'Machine Learning', 'Advanced');

-- Alumni 4 (Amazon - Distributed Systems)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(4, 'Java', 'Advanced'),
(4, 'C++', 'Intermediate'),
(4, 'Distributed Systems', 'Advanced'),
(4, 'SQL', 'Advanced'),
(4, 'REST APIs', 'Advanced');

-- Alumni 5 (Stripe - FinTech)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(5, 'C++', 'Advanced'),
(5, 'SQL', 'Advanced'),
(5, 'System Design', 'Advanced'),
(5, 'REST APIs', 'Advanced'),
(5, 'Security', 'Intermediate');

-- Alumni 6 (Atlassian - Enterprise SaaS)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(6, 'JavaScript', 'Advanced'),
(6, 'React', 'Advanced'),
(6, 'REST APIs', 'Advanced'),
(6, 'Git', 'Advanced'),
(6, 'SQL', 'Intermediate');

-- Alumni 7 (Apple - Mobile Systems)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(7, 'C++', 'Advanced'),
(7, 'Swift', 'Advanced'),
(7, 'Operating Systems', 'Advanced'),
(7, 'Memory Management', 'Advanced');

-- Alumni 8 (Oracle - Database Systems)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(8, 'C++', 'Advanced'),
(8, 'SQL', 'Advanced'),
(8, 'Database Internals', 'Advanced'),
(8, 'Linux', 'Advanced'),
(8, 'Concurrency', 'Advanced');

-- Alumni 9 (Netflix - Cloud Infrastructure)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(9, 'Linux', 'Advanced'),
(9, 'Docker', 'Advanced'),
(9, 'Kubernetes', 'Advanced'),
(9, 'Python', 'Advanced'),
(9, 'Distributed Systems', 'Advanced');

-- Alumni 10 (Meta - AI/ML)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(10, 'Python', 'Advanced'),
(10, 'PyTorch', 'Advanced'),
(10, 'C++', 'Intermediate'),
(10, 'Deep Learning', 'Advanced'),
(10, 'SQL', 'Intermediate');

-- Alumni 11 (Adobe - High-Performance Computing)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(11, 'C++', 'Advanced'),
(11, 'OpenGL', 'Advanced'),
(11, 'Linear Algebra', 'Advanced'),
(11, 'Memory Management', 'Advanced');

-- Alumni 12 (NVIDIA - Systems Engineering)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(12, 'C++', 'Advanced'),
(12, 'CUDA', 'Advanced'),
(12, 'Operating Systems', 'Advanced'),
(12, 'Computer Architecture', 'Advanced');

-- Alumni 13 (Uber - Distributed Systems)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(13, 'Go', 'Advanced'),
(13, 'Distributed Systems', 'Advanced'),
(13, 'REST APIs', 'Advanced'),
(13, 'SQL', 'Advanced'),
(13, 'Docker', 'Intermediate');

-- Alumni 14 (Bloomberg - FinTech)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(14, 'C++', 'Advanced'),
(14, 'Low Latency Systems', 'Advanced'),
(14, 'Linux', 'Advanced'),
(14, 'Concurrency', 'Advanced'),
(14, 'SQL', 'Advanced');

-- Alumni 15 (Cloudflare - Cybersecurity)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(15, 'C++', 'Advanced'),
(15, 'Rust', 'Advanced'),
(15, 'Network Security', 'Advanced'),
(15, 'Linux', 'Advanced'),
(15, 'Cryptography', 'Advanced');

-- Alumni 16 (Palantir - Big Data & Analytics)
INSERT INTO skills (user_id, skill_name, proficiency) VALUES
(16, 'Python', 'Advanced'),
(16, 'SQL', 'Advanced'),
(16, 'Distributed Systems', 'Advanced'),
(16, 'Data Warehousing', 'Advanced'),
(16, 'C++', 'Intermediate');

-- 5. Seed Role Requirements (for Roadmap Generator Gap Analysis)
-- Backend Developer Requirements
INSERT INTO role_requirements (role_name, required_skill, min_proficiency, priority_weight) VALUES
('Backend Developer', 'C++', 'Intermediate', 3),
('Backend Developer', 'SQL', 'Advanced', 3),
('Backend Developer', 'REST APIs', 'Intermediate', 3),
('Backend Developer', 'Git', 'Intermediate', 2),
('Backend Developer', 'Linux', 'Intermediate', 2),
('Backend Developer', 'Docker', 'Beginner', 1),
('Backend Developer', 'System Design', 'Intermediate', 2),
('Backend Developer', 'Distributed Systems', 'Beginner', 1);

-- Frontend Developer Requirements
INSERT INTO role_requirements (role_name, required_skill, min_proficiency, priority_weight) VALUES
('Frontend Developer', 'JavaScript', 'Advanced', 3),
('Frontend Developer', 'HTML/CSS', 'Advanced', 3),
('Frontend Developer', 'React', 'Intermediate', 3),
('Frontend Developer', 'REST APIs', 'Intermediate', 2),
('Frontend Developer', 'Git', 'Intermediate', 2),
('Frontend Developer', 'UI/UX Design', 'Beginner', 1);

-- Systems Engineer Requirements
INSERT INTO role_requirements (role_name, required_skill, min_proficiency, priority_weight) VALUES
('Systems Engineer', 'C++', 'Advanced', 3),
('Systems Engineer', 'Operating Systems', 'Advanced', 3),
('Systems Engineer', 'Linux', 'Advanced', 3),
('Systems Engineer', 'Memory Management', 'Advanced', 3),
('Systems Engineer', 'Concurrency', 'Intermediate', 2),
('Systems Engineer', 'Computer Architecture', 'Intermediate', 2);

-- AI/ML Engineer Requirements
INSERT INTO role_requirements (role_name, required_skill, min_proficiency, priority_weight) VALUES
('AI/ML Engineer', 'Python', 'Advanced', 3),
('AI/ML Engineer', 'PyTorch', 'Intermediate', 3),
('AI/ML Engineer', 'Linear Algebra', 'Advanced', 3),
('AI/ML Engineer', 'Machine Learning', 'Advanced', 3),
('AI/ML Engineer', 'C++', 'Intermediate', 2),
('AI/ML Engineer', 'SQL', 'Beginner', 1);

-- Full Stack Developer Requirements
INSERT INTO role_requirements (role_name, required_skill, min_proficiency, priority_weight) VALUES
('Full Stack Developer', 'JavaScript', 'Advanced', 3),
('Full Stack Developer', 'React', 'Intermediate', 3),
('Full Stack Developer', 'SQL', 'Intermediate', 3),
('Full Stack Developer', 'REST APIs', 'Advanced', 3),
('Full Stack Developer', 'C++', 'Intermediate', 2),
('Full Stack Developer', 'Git', 'Advanced', 2),
('Full Stack Developer', 'Docker', 'Beginner', 1);

-- 6. Seed MCQ Questions (10 items on C++ OOP, Memory, OS, and Algorithms)
INSERT INTO mcq_questions (question_text, option_a, option_b, option_c, option_d, correct_option, category, difficulty) VALUES
(
    'In C++, which Object-Oriented Programming pillar is directly demonstrated when a derived class provides a specific implementation for a pure virtual function declared in an abstract base class?',
    'Encapsulation',
    'Polymorphism',
    'Multiple Inheritance',
    'Operator Overloading',
    'B',
    'C++ OOP',
    'Easy'
),
(
    'What is the primary purpose of the RAII (Resource Acquisition Is Initialization) idiom in standard C++?',
    'To speed up compile-time template instantiation.',
    'To bind resource lifecycle to object lifetime, ensuring automatic cleanup when an object goes out of scope.',
    'To allow runtime garbage collection of unused heap objects.',
    'To bypass access specifiers using friend classes.',
    'B',
    'C++ OOP',
    'Medium'
),
(
    'Which keyword in C++11 and later explicitly instructs the compiler to verify that a member function in a derived class actually overrides a virtual function in a base class?',
    'override',
    'virtual',
    'explicit',
    'final',
    'A',
    'C++ OOP',
    'Easy'
),
(
    'What happens when you call delete on a base class pointer pointing to a derived class object if the base class destructor is NOT virtual?',
    'The derived class destructor is called automatically before the base class destructor.',
    'Undefined behavior occurs, typically resulting in a resource leak because the derived class destructor is not executed.',
    'A compile-time syntax error prevents the build.',
    'std::terminate is immediately invoked by the runtime library.',
    'B',
    'C++ OOP',
    'Medium'
),
(
    'In relational databases like SQLite, what property ensures that all operations within a database transaction are completed entirely or not at all?',
    'Atomicity',
    'Consistency',
    'Isolation',
    'Durability',
    'A',
    'Database',
    'Easy'
),
(
    'Which C++ Smart Pointer should be used when multiple owners need shared management of the same dynamically allocated object on the heap?',
    'std::unique_ptr',
    'std::shared_ptr',
    'std::weak_ptr',
    'std::auto_ptr',
    'B',
    'Memory Management',
    'Easy'
),
(
    'In an HTTP REST architecture, which HTTP status code should a server return when authentication credentials (such as a JWT or session token) are missing or invalid?',
    '400 Bad Request',
    '401 Unauthorized',
    '403 Forbidden',
    '404 Not Found',
    'B',
    'Web Architecture',
    'Medium'
),
(
    'When implementing a custom string class in C++, why is it critical to implement the copy constructor and copy assignment operator (Rule of Three)?',
    'To prevent shallow copying of raw pointers, which leads to double-deletion crashes when objects are destructed.',
    'To enable implicit type conversion from integer literals.',
    'To allow the class to inherit from std::string.',
    'To force the compiler to allocate the object on the stack instead of the heap.',
    'A',
    'C++ OOP',
    'Hard'
),
(
    'What is the worst-case time complexity of searching for a target key in a balanced binary search tree (like std::map or std::set in C++) with N elements?',
    'O(1)',
    'O(log N)',
    'O(N)',
    'O(N log N)',
    'B',
    'Data Structures',
    'Easy'
),
(
    'In Operating Systems, what is a "Deadlock" condition caused by mutual exclusion, hold and wait, no preemption, and circular wait?',
    'When the system CPU utilization reaches 100% due to an infinite loop.',
    'When two or more threads are permanently blocked because each holds a resource and waits for another resource held by someone else in the group.',
    'When virtual memory swapping thrashes the hard disk drive.',
    'When a child process terminates before its parent can invoke the wait() system call.',
    'B',
    'Operating Systems',
    'Medium'
);
