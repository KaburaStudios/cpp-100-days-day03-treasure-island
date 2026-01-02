# cpp-100-days-day03-treasure-island

# Treasure Island (Day 3) - Design Notes

## Goal
A tiny text adventure where the player makes choices. Each choice leads to a new state:
- Win state
- Lose state
- Continue state

## Approach
- Normalize user input (trim + lowercase)
- Use a simple function per "decision point"
- Keep branching readable and easy to extend

## Why this repo looks "professional"
- CMake project (works in Visual Studio 2022)
- Separate src/ and tests/
- CI builds on Windows
- Style and lint configs included
