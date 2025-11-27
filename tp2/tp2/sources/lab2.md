---
author:
    - Camille MONIÈRE (course manager, A. Pr.)
    - Maria MÉNDEZ REAL (teacher, A. Pr.)
    - Adam HENAULT (teacher, Ph.D. Student)
date: November 2025
geometry: top=1.5cm,left=2cm,right=2cm,bottom=2cm
title: The timed programs
subtitle: "Project Lab 2 (expected: 8 h)"
mainfont: Noto Sans
sansfont: Noto Sans
monofont: Noto Sans Mono
highlight-style: pygments
numbersections: true
header-includes:
    - \usepackage{multicol}
    - \usepackage{minted}
    - \setminted{linenos, xleftmargin=20pt, bgcolor=gray!20}
    - \setmintedinline{bgcolor=gray!10}
    - \setmintedinline[text]{bgcolor=gray!10, formatcom=\color{orange!60!black}}
    - \newcommand{\hideFromPandoc}[1]{#1}
    - \hideFromPandoc{
        \let\Begin\begin
        \let\End\end
      }
colorlinks: true
lang: en-GB
---

``` {=html}
<style>
body { max-width: 100ex; }
</style>
```

# The Lore

You are a C developer in a company in the field of home automation, in the software security division.`\\`{=latex}
You received an e-mail from a co-worker.

```{.text}
Hey <insert your name>,

I have a task that require your expertise.
I have produced two programs: one securely copies a file,
and the other calculates the hash of a file and stores it into another.
Can you audit them, patch them if needed, and report everything to me ?

I will provide you a test platform on the server.

Send me patches if any, and a report, as soon as possible. Thanks !

Regards,
Justin TAYME
```

# Directions
## Generalities

In this lab, you will have to use and explore several programs, to understand important notions, and to be able to reformulate them.
You will understand why *suid* programs are less and less used nowadays, and experience how much timing is an important notion in security.`\\`{=latex}
The programs are given in an archive on Moodle, as well as guidelines to compile, set them up, and use them.

Your tasks are^[These tasks **are not** questions. The report should be structured.]:

- Explain your analysis protocol (threats identified, ideas, assessment method...),
- Explain what the programs are supposed to do (be imaginative),
- Explain what are the issues,
- Explain the solution you can bring in terms of design,
- Patch the vulnerabilities in the code, and provide the commented patch.

On moodle, you will find a TGZ archive named `test-set.tar.gz`. This contains several projects. You will have to extract the tarball somewhere with "`tar -xvzf test-set.tar.gz`", then work on its content.

You must write patches and a report addressing the points above.
Again, to help you choose the level of language, a bit of context is given in the next section.

## Report format

The report have to be a PDF file. You are encouraged to write it using Markdown and convert to PDF using `pandoc` (like the current document). The result should be named `group_x_y_report.pdf`^[Replace "x" and "y" by the number and letter of your group].
You will find a presentation of Markdown [here](https://www.markdownguide.org/getting-started/), and explanations on the syntax [here](https://www.markdownguide.org/basic-syntax/).
To convert a Markdown file using `pandoc`, on a UBS machine, you can run:

```sh
pandoc --highlight-style=pygments --pdf-engine=pdflatex --standalone --to pdf \
    -o group_x_y_report.pdf  group_x_y_report.md
```

You may also use the Markdown template available on the [forge](https://forgens.univ-ubs.fr/gitlab/moniere/template-markdown-pandoc)^[https://forgens.univ-ubs.fr/gitlab/moniere/template-markdown-pandoc].

## Patch format

The patch must be an all-in-one text file named `group_x_y_patch.txt`.
To create it on Linux, if you have an initialized git repository in the extracted *test-set*, use the method you used in lab 2.

On Moodle, you have access to a *Project Lab 2 assignment*, where you can provide the report alongside the patch to us.

This lab is graded. The clarity of the report and its structure are evaluated, as well as the content itself.
Yet again, exploiting is far from enough.
You need to explain, diagnose, trace back issues and conceptual defects.
The patch quality and the explanations about the fixes are thus both evaluated.

# Context

For the sake of experimentation, some rules need to be ignored, and some actions must be taken.
The first two programs must be owned by the *root* user (uid `0`) and must have the *suid* bit set.
To do that without endangering the university nor your own system, you have to run the programs in a virtual system (or at least, in a container).
You may use, for instance, the one entrusted to you on `caps-machine.univ-ubs.fr`.

First, connect to the server using `ssh <username>@caps-machine.univ-ubs.fr`, and use the password.
More directions should have been given in an e-mail.
Then, start a tmux server using `tmux`.
You are **strongly** encouraged to use git to synchronize files between the environment and your machines, using the [forge](https://forgens.univ-ubs.fr/gitlab) for instance.

You can, for each project, run:

```{.sh .numberLines}
cd project_vX # Where X is '0' or '1'
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release # or Debug
cmake --build build -j
```

The `cmake` at line 1 configure the program, while at line 2, it builds it.
You should take a peak at what is actually done in the `CMakeLists.txt`, especially inside the `add_custom_command()`{.CMake} directive (line 25 in v0 and 28 in v1)...

You can also use the provided top-level Makefile `project.mk` like so:

```{.bash .numberLines}
# To make both project in release
make -f project.mk
# To make both projects in debug
make -f project.mk BUILD_TYPE=Debug
# To clean
make -f project.mk clean
# To clear
make -f project.mk clear
```

## Nota Bene

1. Markdown introduction: `https://www.markdownguide.org/getting-started/`
2. Markdown syntax: `https://www.markdownguide.org/basic-syntax/`
