---
author:
    - Camille MONIÈRE (course manager, A. Pr.)
    - Maria Mendez-Real (teacher, A. Pr.)
    - Adam HENAULT (teacher, Ph.D. Stud.)
date: November 2025
geometry: top=1.5cm,left=2cm,right=2cm,bottom=2cm
title: The unknown program
subtitle: "Project Lab 1 - Part 1 (expected: 8 h)" 
mainfont: Noto Sans
sansfont: Noto Sans
monofont: Noto Sans Mono
highlight-style: pygments
numbersections: true
header-includes:
    - \usepackage{multicol}
    - \usepackage{minted}
    - \setminted{linenos}
    - \newcommand{\hideFromPandoc}[1]{#1}
    - \hideFromPandoc{
        \let\Begin\begin
        \let\End\end
      }
    - \setminted{
          bgcolor=gray!20,
      }
colorlinks: true
lang: en-GB
---

``` {=html}
<style>
body { max-width: 100ex; }
</style>
```

# The lore

You are a C developer in a company in the field of home automation, in the software security division.
Your manager enters your office :

"Hey, we have an issue with our legacy connected door lock system.
It is quite old ; last version is from 2002.
It embeds a small single board computer hidden behind the door, and read two signals from sensors using 1b-wires, themselves locked behind the door.`\\`{=latex}
It runs a test, and when true, if the user wants to (as asked on an UART-connected terminal), it opens the door.
The door remains closed otherwise."

![door-locker depiction`\label{fig:door-locker}`{=latex}](door-locker.pdf){ width=70% latex-placement=b! }

"It works great and all, but some strange behaviours have been reported by users, so we want to upgrade the system.
To reduce costs, we want to reuse as much as possible.
The thing is antiquated, but hey, it works.
On this thumb drive, you'll find the program we use.
We are currently searching for the sources, but your colleagues said it was not a problem.
Can you find how this work and tell me if it can be used safely ?"

She hands you the drive. You can get to it !


# Directions

## Generalities

In this lab, you will have to use Ghidra, your knowledge of C programming and any other tool to experiment on a program.
This program IS vulnerable, but it has several vulnerabilities.
Your tasks are :

- Explain the method you used (Ghidra usage, another tool…),
- Study the program, and report on its internal functioning, its normal behaviour,
- Establish a pseudo threat model (what should the program do, what should it be secure against...)
- Find how many vulnerabilities it has, considering these normal behaviour and threat model, and ranking them,
- Find and explain the root causes of vulnerabilities you have found,
- Propose one or several ways to exploit them, and optionally provide demonstrating material,
- Based on this knowledge, propose different levels of mitigation or fixes (system, compilation, code).

On moodle, you will find an executable file named `door-locker`{ .bash }. This is your target. You may need to make it executable using "`chmod +x ./door-locker`{ .bash }".

You must write a report addressing all the points above, as precisely and as clearly as possible.

The report have to be a PDF. To generate it, you are encouraged to use LaTeX and TeXLive or a markdown file with Pandoc, but the only requirement is for it to be a PDF.
On moodle, you have access to a *PL 1 - Part 1 assignment*, where you can provide the report to us.

The lab is graded as a group work, while your attendance rate influence the individual grade. You can work on the lab outside of course hours, but have to focus on them during sessions.

Note that the vulnerability is blatant.
Thus, finding it (and exploiting it) **IS** a tiny part of the lab.
The real work consists in exhaustively explaining and diagnosing the issue and its potential root cause.

## Report format

Your report MUST be a PDF. Nothing else will be accepted.
You may, however, use Markdown to typeset it, taking inspiration from this lab subject.
It has been compiled using:

```{.bash .numberLines}
    pandoc --pdf-engine=lualatex --pdf-engine-opt="--shell-escape" \
        --pdf-engine-opt="--interaction=batchmode" --to pdf        \
        --standalone -o lab1.pdf lab1.md
```

The tools `pandoc` and `lualatex` are available on the UBS machines, but you must source the TeXlive 20025 varenv to have an up-to-date version, i.e., `source /ubs/soft/texlive/varenv`.

## Two part project lab

This lab is in two part, and this is the first and most complicated one. The second part cannot be accessed until the second 4-hours session.
Part 1 represents two thirds of the grade, and part 2 represents the last third, i.e.:

$$PL1 =  \frac{2 \times PL1_{P1} + PL1_{P2}}{3}$$

After the first session, to access part 2, you can submit your report, and it will give you access to part 2 at the next session.
Be meticulous, because you cannot modify your submission afterwards.

If you struggle too much, you can ask access to part 2 before submitting part 1, but it will cost you 6 points (max 14/20) on part 1 (i.e., 4 points on the whole lab, so max 16/20).
However, it should help you understand more about the program, allowing a better completion.
At the end of the first session, if you think you need it, ask to your lab supervisor.

