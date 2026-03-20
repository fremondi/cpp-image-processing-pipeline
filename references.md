# References

This file tracks external references used while building or documenting the
project. When you rely on outside material, add it here so the team can review
it easily.

## How to use this file

- Add one short entry per source.
- Include enough detail for someone else to find the same material again.
- Prefer official documentation, academic sources, or widely trusted references.
- Note what part of the project the source informed.
- If you used API or library documentation, record the exact page rather than
  only the top-level site.
- Keep local project files and external references separate so reviewers can see
  quickly what came from outside the repository.

## Suggested entry format

```md
- Title or resource name
  - Link: https://example.com
  - Used for: Brief note on the implementation, design, or documentation it informed
  - Accessed: YYYY-MM-DD
```

## Suggested categories

- Project briefs or local repository documents
- External API or library documentation
- Papers, articles, or standards
- Tooling or formatting references used for docs and automation

## Initial project references

- Advanced Programming group project brief
  - Link: `./AdvProg_GroupProject_2026.pdf`
  - Used for: Core project requirements and expected deliverables
  - Accessed: 2026-03-16

- Advanced Programming project briefing
  - Link: `./AdvProg_ProjectBriefing_2026.pdf`
  - Used for: Supporting project context and course guidance
  - Accessed: 2026-03-16

## Task-specific references

- Local benchmark harness for 2D filter optimisation work
  - Link: `./benchmarks/filter_speed_compare.cpp`
  - Used for: Comparing preserved pre-optimisation implementations of `HistogramFilter`, `GreyscaleFilter`, `ThresholdFilter`, and `BoxBlurFilter` against the current code during performance tuning
  - Accessed: 2026-03-19

- Local benchmark harness for sharpen and emboss optimisation work
  - Link: `./benchmarks/emboss_sharpen_speed_compare.cpp`
  - Used for: Comparing preserved pre-optimisation implementations of `SharpenFilter`, `EmbossFilter`, and the shared convolution path against the current code during performance tuning
  - Accessed: 2026-03-20

- W3C Web Content Accessibility Guidelines (WCAG) 2.0, relative luminance definition
  - Link: https://www.w3.org/WAI/GL/WCAG20/WD-WCAG20-20070220/
  - Used for: Greyscale luminance weights used by `GreyscaleFilter` and the shared luminance helper (`0.2126R + 0.7152G + 0.0722B`)
  - Accessed: 2026-03-16

- OpenCV documentation, "Changing the contrast and brightness of an image!"
  - Link: https://docs.opencv.org/4.x/d3/dc1/tutorial_basic_linear_transform.html
  - Used for: Brightness adjustment as a constant per-pixel offset with saturation/clamping to the valid 8-bit range
  - Accessed: 2026-03-17

- Huang, T. S., Yang, G. J., and Tang, G. Y., "A Fast Two-Dimensional Median Filtering Algorithm"
  - Link: https://doi.org/10.1109/TASSP.1979.1163188
  - Used for: Background on histogram-based median selection for 8-bit neighbourhood values used by `hist_median`
  - Accessed: 2026-03-17

- GitHub Docs, "Basic writing and formatting syntax"
  - Link: https://docs.github.com/en/get-started/writing-on-github
  - Used for: Root project Markdown docs structure and formatting in files such as `README.md`, `contributing.md`, and `references.md`
  - Accessed: 2026-03-17

- Threshold/SaltPepper/MedianBlur3D test suites
  - Link: `gemini.google.com`
  - Used for: Brainstorming base and edge test cases, code implementation
  - Accessed: 2026-03-17

- Doxyfile
  - Link: `gemini.google.com`
  - Used for: Finetuning Doxygen configuration file to this project
  - Accessed: 2026-03-18

## Tooling acknowledgement

- OpenAI Codex
  - Link: https://openai.com/codex/
  - Used for: AI-assisted coding support, optimisation review, brainstorming on the overall project structure, and drafting/editing of documentation and report sections
