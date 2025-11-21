# Digital Image Processing in C (STM32)

This repository includes basic image processing algorithms implemented in pure C for the **STM32 Nucleo-F446RE** microcontroller.

## Included Tasks
- **Histogram Calculation**  
  Computes 0–255 grayscale histogram of an image.

- **Histogram Equalization**  
  Uses CDF-based mapping to enhance contrast.  
  Also includes a simple handwritten derivation of the formula.

- **2D Convolution**  
  Generic K×K convolution with zero-padding (blur, sharpen, Sobel, etc.).

- **Median Filtering (3×3)**  
  Short and compact implementation using 9-element sorting.

## Target Platform
- STM32 Nucleo-F446RE  
- ARM Cortex-M4F  
- No dynamic memory, integer-based, embedded-friendly functions.

## Usage
Each function follows a simple format:

```c
function(input, output, width, height);
