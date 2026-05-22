## Assignment 2

The purpose of this assignment is to understand and implement edge detection techniques using OpenCV. You will experiment with different filters, edge detection algorithms, and simple evaluation metrics on your chosen dataset of images.

**ToDO for the completion of the assignment:**

### Dataset
- Select a set of **3 – 5 images** that contain varying levels of detail (e.g., natural scenes, buildings, text, textures). 
  All processing steps will be applied to **each image**.


## Edge Detection in the Spatial Domain
You will implement the following edge detection methods for every image in your dataset:

### 1. Gaussian Filtering
- Use a Gaussian filter to smooth the image before detecting edges.
- Experiment with different kernel sizes (e.g. 3×3, 5×5, 7×7). 
- Compare how smoothing affects edge detection in subsequent steps.

### 2. Sobel Edge Detection
- Compute the horizontal and vertical gradients using 3x3 Sobel filter (manually using convolution kernels). 
- Combine them to compute the gradient magnitude. 
- Apply histogram-based thresholding (manually selecting a valley in the gradient histogram) on the gradient magnitude.

### 3. Prewitt Edge Detection
- Implement the Prewitt operator manually using convolution kernels. 
- Compute the gradient magnitude and apply histogram-based thresholding on the gradient magnitude.
- Compare the Prewitt result with Sobel.

### 4. Laplacian Edge Detection
- Apply the Laplacian operator to compute the second derivative of the image (manually using convolution kernels). 
- Evaluate the sensitivity to noise by comparing with and without Gaussian smoothing.

### 5. Canny Edge Detection
- Use OpenCV’s built-in Canny detector. 
- Experiment with **different threshold pairs** to observe sensitivity and noise robustness.


## Edge Detection in the Frequency Domain
You will implement the following edge detection methods for every image in your dataset:

### 1. High-Pass Filtering via FFT
- Compute the 2D Fourier transform of the image. 
- Construct a high-pass filter mask and apply it in the frequency domain. 
- Reconstruct the filtered image using the inverse Fourier transform.

### 2. Experiment with Multiple Filter Sizes
- Use **2–3 different cutoff radii** for the high-pass filter and compare (different sizes of the low-frequency “blocked” area).
- Discuss how the cutoff radius affects the clarity and noise level of the resulting edge maps.

### 3. Visualize Frequency Spectra (Extra)
- Display:
  - the log-magnitude spectrum before filtering 
  - the spectrum after high-pass filtering 

## Simple Quantitative Evaluation
For each edge detector and each image, compute:

### Edge Density
edge_density = number_of_edge_pixels / total_pixels

This simple metric allows comparing how aggressively each detector extracts edges. A small table comparing:
- Sobel 
- Prewitt 
- Laplacian 
- Canny 
- High-Pass (FFT)

## Documentation
You must submit:
- A **Jupyter Notebook** implementing all the edge detection methods. 
- Visual comparisons for each method across all images. 
- An **analysis** discussing:
  - differences between methods 
  - effect of smoothing 
  - noise sensitivity 
  - comparison of spatial vs frequency domain 
  - extra observations

