## Assignment 1

**Packages**
The first packages to be installed concern the following image processing libraries:

* [matplotlib](https://matplotlib.org/)
* [imageio](https://imageio.readthedocs.io/en/stable/)
* [numpy](https://numpy.org/)


**Preparation** for the coding session:

- Install Jupyter Notebook in a Miniconda environment as described in the file 'Instructions.md'.
- Install the libraries mentioned above using pip in the ece457_env environment.
- Create your first notebook and familiarize yourself with the logic of cells, as well as saving and loading the notebook through the online manual.

**ToDO** for the completion of the first assignment:
*Part 1*
- Load an Image: Load an RGB image of your choice (built-in function).

- Convert to Grayscale: Convert the loaded image to grayscale using the transformation function: s = T(z) = 0.3 * Zr + 0.6 * Zg + 0.1 * Zb. 
Note that r,g, and b correspond to the red, green, and blue channels, respectively.

- Compute Histogram: Calculate and display the histogram of pixel intensities for the grayscale image using your custom function. Analyze the histogram to identify a suitable threshold value based on the method discussed in class.

- Convert to Binary Image: Using the identified threshold from the histogram, convert the grayscale image to a binary image (black and white) using your custom function. 

- Explore Threshold Variations: Experiment with at least two additional threshold values (higher and lower than your initial choice) to generate different binary images. Display these binary images alongside the original and grayscale images for comparison in a single output.

- Pixel Count Analysis: For each binary image generated, count and report the number of white and black pixels. Discuss how changes in the threshold affect the distribution of pixels in the binary images.

Note: Apply your code to five RGB images of your choice.

*Part 2*
- You are given a clean image named, "peppers" and an image corrupted by additive white Gaussian noise (gaussian_noise_peppers). Apply following filtering operations:
 - Filter the noisy image using a 7×7 Gaussian filter with variance equals to 2. 
 - Filter the noisy image using a box filter of the same size.
 - Compare the PSNR (built-in function) of both of the denoised images to that of the clean image and state which method gives the superior result. 
 
- You are also given an image corrupted by salt and pepper noise (saltandpepper_noise_peppers). Apply the following filtering operations:
 - Filter the noisy image using the same Gaussian filter as used in the previous question. 
 - Filter the noisy image using a median filter of the same size. 
 - Compare the PSNR (built-in function) of both of the denoised images to that of the clean image and state which method gives a better result. 


Note: 
- You must implement the Gaussian kernel generation and the convolution process manually (i.e., using your own code rather than built-in filtering functions).
- Before applying the filtering operations, convert the noisy RGB images to grayscale using the same transformation function as in Part 1.

**Documentation:
- Create a Jupyter Notebook to document your process. Include code snippets for each step, with comments explaining what each part does. Add markdown cells to summarize findings and observations for each step, particularly focusing on the histogram analysis and pixel count results.

**Submission Requirements:
- Submit your Notebook file (.ipynb) along with any images used. Ensure that all cells are executed and your notebook is organized and easy to follow.
