# Final C Project: Snake

**Team size:** 2 students  
**Duration:** 3 weeks alongside other classes  
**Difficulty:** Introductory–medium  
**Maximum score:** 100 points  
**Planning allowance:** approximately 15–20 hours per student in total; this is a planning estimate, not a grading criterion.

## Task

Build a grid-based Snake game. The snake moves automatically, grows when it eats food, and loses when its head hits a wall or its body. The goal is to earn the highest score.

## Required scope

One rectangular grid, one snake, one food item at a time, and wall collisions. Use simple coloured cells or ASCII characters. The full board is a win condition. No multiplayer, pathfinding, or level editor is required.

## Technical requirements

- Write the game in **C**. Use structs, dynamic memory, functions, loops, and conditions meaningfully. Use strings for menu text and messages.
- Use **raylib** for graphics and input. Snake may instead use PDCurses on Windows or ncurses on Linux/macOS. Library installation is not a graded feature.
- Libraries may handle drawing, input, timing, audio, and primitive collision checks. The team must implement the game rules and state updates; do not submit an existing game with only visual changes.
- Separate input, updates, and drawing. Use multiple `.c` / `.h` files where useful and avoid putting the entire game in `main()`.
- **Structures are required:** model every game entity as a `struct`, and group the whole game in one game-state struct that is passed to functions by pointer instead of using global variables. Use `typedef`, and at least one nested struct or enum (for example a vector/position inside an entity, or a game-state enum).
- **Dynamic memory allocation is required:** entity collections and the game state must be allocated on the heap with `malloc`/`calloc` (and `realloc` where the task says so), not as fixed-size global or stack arrays. Check every allocation for `NULL`, keep an explicit capacity and active count, prevent out-of-bounds access, and `free` all memory on exit and on every restart or level change. Provide `*_create` / `*_destroy` style functions for each module.
- Movement must be controlled by elapsed time or a fixed update interval, rather than unrestricted loop speed. Pausing must stop simulation updates.
- Simple shapes or characters are sufficient. Custom artwork and audio are optional and do not earn points in this rubric.
- Support one documented desktop operating system. Cross-platform compilation is optional.

## Grading rules

- **Maximum: 100 points.** Sum the points earned in the rubric. All listed features are required for full marks; a missing feature loses its own points.
- Parenthesized subcriteria are independently scored and sum to each row's total. Award full subcriterion points for reliable behaviour, half for a demonstrated but incomplete/buggy implementation, and zero if absent or nonfunctional. Half-points are allowed.
- Grade working behaviour, not just the presence of code. An isolated working module can earn its relevant points if the student can demonstrate it; do not award integration behaviour that has not been shown.
- Avoid double deductions for the same defect unless it prevents two separately assessed behaviours. Score visual polish only insofar as the rubric requires a readable, usable interface.
- Optional extras cannot replace required features or raise the total above 100.
- This is a team-product score. Each member must identify their contribution and explain it during the demonstration; any individual adjustments must follow the course's announced policy.
- If a 0–10 numerical score is needed, use **total points / 10**, before applying the institution's passing and rounding rules.

## Shared quality criteria — 15 points

| Criterion | Acceptance criteria and point split | Points |
| :--- | :--- | ---: |
| C design and reliability | Well-designed structs, including a game-state struct passed by pointer (2); clear functions and separation of responsibilities (2); correct dynamic memory: checked `malloc`/`calloc`/`realloc`, safe bounds, no leaks or double frees, and everything freed on exit and restart (3). | 7 |
| Submission and explanation | README with dependencies, exact build/run commands, and controls (1); test checklist with observed results, known issues, and a memory-check report from Valgrind, AddressSanitizer, or `leaks` on macOS (1); contribution table and explanation of the main data structures (1). | 3 |
| Git management, branches, and issues (required) | Repository with regular, meaningful commits from every member, visible in the history (2); feature branches merged into the main branch, with no single all-in-one commit (2); issues used to plan and track tasks/bugs, referenced from commits or merge/pull requests (1). | 5 |
| **Subtotal** | | **15** |

## Submission

Submit the complete source, necessary assets, and a README. Include a contribution table with each member's name, implemented functions/modules, and tests performed. Provide a short test checklist covering the project-specific cases below. The project must build from the submitted instructions without relying on an undocumented local file path. Submit the Git repository (link or archive including history); the history, branches, and issues are assessed under the shared criteria.

Give a **5–7 minute live demonstration**, shared by all members: start the game, show its main mechanics, demonstrate an end condition and restart, and explain one significant implementation decision. If a rare case is difficult to reach, provide a clearly labelled test mode; it must use the same game logic.

## Game features — 85 points

| Feature | Acceptance criteria and point split | Points |
| :--- | :--- | ---: |
| Movement and controls | Automatic grid movement at a controlled interval (8); arrow keys or WASD without Enter (4); prevent a direct 180-degree turn, including multiple key presses between movement steps (3). | 15 |
| Snake body and growth | Store ordered body segments in a heap-allocated array of segment structs that starts small and is enlarged with `realloc` (capacity doubling) as the snake grows, and make them follow the head (12); grow by exactly one segment after eating while preserving body order (8). | 20 |
| Food generation | Place food inside the playable grid (4); never place food on the snake (4); handle a full grid without hanging and display a win (2). | 10 |
| Collision rules | Detect wall collision (4); detect self-collision (4); correctly allow moving into the old tail cell when the tail moves away on that tick (2). | 10 |
| Score display | Increase score once per food item (3); show the current score clearly (2). | 5 |
| Game states | Start screen and controls (2); pause/resume (3); game-over/win display and complete restart without relaunching (5). | 10 |
| Difficulty progression | Offer two starting speeds (4); increase speed after a defined number of foods, with a sensible upper limit (6). | 10 |
| Persistent high score | Save and reload the best score (3); handle a missing or malformed score file safely (2). | 5 |
| **Gameplay subtotal** | | **85** |
| **Shared quality criteria** | See the 15-point table above. | **15** |
| **Total** | | **100** |

## Suggested team responsibilities

| Member | Primary ownership |
| :--- | :--- |
| Student 1 | Snake representation, movement, turning, body updates, growth, and collisions. |
| Student 2 | Food generation, menus, timing/difficulty settings, score display, and high-score file handling. |

Ownership is a starting point, not a restriction. All members must contribute code, review a teammate’s module, and participate in integration and testing. Agree on shared structs and function interfaces before dividing implementation.

## Demonstration and test checklist

- [ ] Try opposite direction keys and rapid turns between two ticks.
- [ ] Grow the snake past its initial capacity to trigger `realloc`; verify no segment is lost or corrupted.
- [ ] Run the game under a memory checker through several restarts and confirm there are no leaks or invalid accesses.
- [ ] Eat several foods and verify that the body stays ordered and grows once per food.
- [ ] Hit every wall and deliberately collide with the body.
- [ ] Test entering a tail cell that is being vacated.
- [ ] Use a nearly full board to verify food placement and the full-board win condition.
- [ ] Pause, resume, lose, and restart; confirm that the score, length, and speed reset.
- [ ] Start with no high-score file, save a new record, restart the program, and test malformed file contents.

## Optional extensions

Optional, ungraded: obstacles, alternate visual themes, sound effects, or two-player mode. Finish and test the required scope before adding extras.