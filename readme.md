# Connect 4 and Negamax

## Intro

This was the 2nd(?) assignment for Advanced Game Development. I implemented Connect 4 so that players can play against eachother or an AI. I also added the ability to animate pieces from the top of the column into their final spot.

### Setup

For Connect 4, I focused on these areas:

- `setUpBoard()`:
  - Configured a 7×6 grid and enabled all squares (no checkerboard pattern).
  - Marked the AI player when AI is enabled so the main loop can call `updateAI()` automatically.

- `actionForEmptyHolder()`:
  - Allowed clicking anywhere in a column; I compute the lowest empty row and target that cell.
  - I create the piece at the column’s top cell and call `moveTo()` to animate the fall into place.
  - I assign the piece to the destination cell immediately to avoid race conditions during animation.

- `checkForWinner()` and draws:
  - Implemented a straightforward scan for horizontal, vertical, and both diagonals.
  - Draws are detected by checking the top row for any empty cells.

### Negamax

I implemented a pure Negamax with alpha–beta pruning for the AI:

- Root selection (`getBestMove()`):
  - Simulate dropping a yellow piece in each legal column, call Negamax, then undo the move.
  - Keep the column that returns the highest score.

- Core search (`negamax(depth, alpha, beta, color)`):
  - `color` is +1 for AI (yellow) and −1 for the human (red). This lets me keep the algorithm symmetric and multiply evaluations by `color` so results are always from the side-to-move’s perspective.
  - Terminal checks happen first via `checkForWinner()` and `checkForDraw()` (0).
  - Leaf nodes use `evaluateBoard()`, which heuristically rewards longer aligned sequences (positive for AI, negative for human).
  - The recursive step flips perspective: `score = -negamax(depth-1, -beta, -alpha, -color)` and prunes when `alpha >= beta`.

#### Notes

- I chose to simulate with `makeMove()`/`undoMove()` on the real grid for clarity. If I revisit this, I might switch the search to a lightweight array or bitboard model for speed.
- The heuristic is intentionally simple (counting aligned sequences) and works well at shallow depths. There’s room to improve with better move ordering..
