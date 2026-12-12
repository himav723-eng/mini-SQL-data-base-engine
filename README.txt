MINI SQL DATABASE ENGINE - SIMPLE VERSION
==========================================

WHAT IS INCLUDED
- main.c: C source code
- START_PROJECT.bat: double-click launcher for Windows
- students.txt: created automatically when data is saved

HOW TO START
1. Extract this ZIP file.
2. Open the extracted folder.
3. Double-click START_PROJECT.bat.
4. Type HELP inside the program to see the commands.

IMPORTANT
- GCC must be installed and available in PATH.
- The launcher compiles the program automatically the first time.
- Later launches reuse mini_sql.exe, so you do not need to type GCC commands.
- Student data is saved in students.txt in this folder.

SUPPORTED COMMANDS
1. CREATE TABLE students
2. INSERT INTO students VALUES (1, Geethika, 95)
3. SELECT * FROM students
4. DELETE FROM students WHERE id = 1
5. HELP
6. EXIT

NOTES
- This is a small educational SQL-style database engine, not a full SQL server.
- Use one-word student names (no spaces).
- Marks must be between 0 and 100.
- Do not delete students.txt if you want to keep saved records.
