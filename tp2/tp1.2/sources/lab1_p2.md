---
author:
    - Camille MONIÈRE (course manager, A. Pr.)
    - Maria MÉNDEZ REAL (teacher, A. Pr.)
    - Adam HENAULT (teacher, Ph.D. Student)
date: November 2024
geometry: top=1.5cm,left=2cm,right=2cm,bottom=2cm
title: The bad code
subtitle: "Project Lab 1 - Part 2 (expected: 4 h)"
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

`{\color{red}`{=latex} *Note that the lore **is not** directions and as such, **shall not** be substituted to directions*. `}`{=latex}

You are a C developer in a company in the field of home automation, in the software security division.`\\`{=latex}
An e-mail arrives.

```
Dear \<insert your name\>,

We have found the original project of the "door-locker" program.
Patch it as you see fit, and send me the patch.
Oh, and we still need the legacy version of the program.
So, you must find a way to replicate it, bugs and security issues included.

I will need that as soon as possible, thank you.

Professionally,
Ms. Agnes AGERSON, Senior Security Engineer
```

# Directions

## Generalities

In this lab, you will have to use your knowledge of secure programming, of the C language, the information gathered during the first lab, and any tool you see fit.
You have been given access to the source code of the program from PL 1 (*The unknown program*).`\\`{=latex}
None of the previous attacks should even crash the program.
You should specify, design, and at best, implement mechanisms preventing the same mistakes and bugs.
For instance, the program should be resistant to fuzzing attack on its attack surface.
Your tasks are^[These tasks **are not** questions. The report should be structured.]:

- Explain your analysis protocol (Report the threats identified, ideas, assessment method...),
- Find the legacy options, i.e. begin by filling "`LEGCFLAGS =`{.makefile}" and "`LEGLDFLAGS =`{.makefile}" in the original Makefile (do not use them for your patched program),
- Explain what are those options and what they do,
- Explain which should be removed and how it will enhance security,
- Find and report the problematic lines in the source code,
- Patch the vulnerabilities in the code, and provide the patch with comments,
- Report on future processes that may prevent such mistakes.

On moodle, you will find a TGZ archive named `door-locker.tar.gz`.
This is the "*door locker*" project.
You will have to extract the project somewhere with `tar -xvzf door-locker.tar.gz`.
Initialize a git repository, and you can begin working.
You must write a patch and a report addressing the points above.

This lab is graded. The clarity of the report and its structure are evaluated, as well as the content itself.
The patch quality and the explanations about the fixes are both evaluated.
On Moodle, you have access to a *PL 1 - Part 2 assignment*, where you can provide the report alongside the patch to us.

## Report format

The report have to be a PDF file generated from Markdown (like the current document^[Ignore fancy `<...>`{.html} and things related to `minted`{.html}, it is `\LaTeX{}`{=latex} type setting]) named `group_x_y_report.pdf`.
You will find a presentation of Markdown [here](https://www.markdownguide.org/getting-started/), and explanations on the syntax [here](https://www.markdownguide.org/basic-syntax/).
A very bare-bones template can be found [here](https://forgens.univ-ubs.fr/gitlab/moniere/template-markdown-pandoc)^[https://forgens.univ-ubs.fr/gitlab/moniere/template-markdown-pandoc] and should be renamed `group_x_y_report.md` (but you may use your own file as well).
Then, use `pandoc` to convert the file, using:

```{ escapeinside=<> }
<\textcolor{OliveGreen}{pandoc}> --pdf-engine=pdflatex --standalone --to pdf \
    -o group_x_y_report.pdf group_x_y_report.md 
```

## Patch production

The patch must be an all-in-one text file named `group_x_y_patch.txt`.
To create it on Linux, if you have an initialized a git repository (it should be) in the project, you can do:

```bash
cd path/to/project
git diff --patch initialcommit > group_x_y_patch.txt
```

If you have not used git, well... You can still do a `diff` of the initial project with your modified version.
Supposing you have both the modified project `mods` and the original one `orig` alongside, you can do:

```bash
cd path/to/parent/of/origNmods
diff --unified --recursive mods orig > group_x_y_patch.txt
```



## Nota Bene

1. Markdown introduction: `https://www.markdownguide.org/getting-started/`
2. Markdown syntax: `https://www.markdownguide.org/basic-syntax/`
