#!/bin/bash

xelatex -interaction=nonstopmode main.tex

xelatex -interaction=nonstopmode main.tex

echo "Compilation complete! Check main.pdf"