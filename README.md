# Chess Engine in C

## Main Goal
To create a 2000+ Elo chess engine from scratch in pure C, with the addition of various mini chess games and multiplayer gameplay later. Multiple versions of bots will be created to simulate bot-vs-bot games—using Sequential Probability Ratio Test (SPRT) self-play to validate upgrades and Gauntlet matches against calibrated engines to measure final Elo.

## Build & Run
```bash
gcc src/*.c -o chess.exe
./chess.exe
```

## Roadmap

### Phase 1: Board Representation & Legal Move Engine
- [x] Project setup & core structs (`Position`, `Move`, `MoveList`, 4-bit `castle_rights` bitmask)
- [ ] FEN string parser (`load_fen`) & terminal ASCII board printer (`print_board`)
- [ ] Square attack detection (`is_square_attacked`) & in-check detection
- [ ] Pseudo-legal move generation (pawns, knights, sliders, castling, en passant, promotions)
- [ ] Incremental `make_move` & `unmake_move` using an `Undo` state stack
- [ ] Perft (Performance Test) suite & Nodes-Per-Second (NPS) benchmark to verify 100% rule accuracy

### Phase 2: Evaluation & Search Brain
- [ ] 64-bit Zobrist hashing (`unsigned long long` keys updated incrementally on each move)
- [ ] Transposition Table
- [ ] Static evaluation (material balance + Piece-Square Tables for piece positioning)
- [ ] Negamax search with Alpha-Beta pruning
- [ ] Tapered evaluation (creation of different PSTs for midgame and endgame and smooth transition between them using math)
- [ ] Move ordering (Transposition Table best move, MVV-LVA captures, Killer moves)
- [ ] Quiescence search (searching capture chains at leaf nodes to prevent the horizon effect)
- [ ] Iterative deepening loop

### Phase 3: UCI Protocol & Graphical Interface
- [ ] Universal Chess Interface (UCI) protocol (`uci`, `isready`, `position`, `go`, `bestmove`) for external GUIs and Elo testing
- [ ] Move clock & basic time management
- [ ] 2D graphical interface using Raylib

## Testing Goals & Data Collection
1. **100% Chess Rule Accuracy (Perft):** Compare total legal move counts at multiple depths on standard test positions (Startpos, Kiwipete) against verified chess tables to confirm zero rule bugs.
2. **Calculation Speed & Memory Usage (Nodes Per Second):** Measure how many positions per second (NPS) the engine calculates, along with struct and binary sizes.
3. **Puzzle Solve Rate:** Test the engine on curated checkmate and tactical puzzles to record how many it solves.
4. **Bot-vs-Bot Elo & Match Stats:** Collect Win/Draw/Loss records, Elo gains across bot versions (via SPRT self-play), and final rating verification (via Gauntlet matches against calibrated UCI engines) to confirm **2000+ Elo** with zero crashes or illegal moves.