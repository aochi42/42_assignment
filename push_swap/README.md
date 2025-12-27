*This project has been created as part of the 42 curriculum by aochi.*

## Description
push_swap sorts a stack of integers using a restricted set of stack operations and prints
those operations to standard output. This implementation indexes values and uses small
hard-coded sorts for 2-5 elements; for 6 or more elements it uses a radix sort over the
indexed ranks.

## Instructions
- Build: `make`
- Run: `./push_swap 2 1 3 6 5 8`
- You can also pass a single quoted string: `./push_swap "2 1 3 6 5 8"`

## Resources
- 42 push_swap subject (PDF provided with the project)
- Radix sort overview: https://en.wikipedia.org/wiki/Radix_sort
- AI usage: Codex was used to scaffold the structure and double-check edge cases;
  the final implementation was reviewed and understood by the author.
