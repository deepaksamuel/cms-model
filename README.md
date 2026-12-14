# CMS tracker demo

Requirements:
- ROOT, Geant4. If not install, follow the commands at https://deepaksamuel.github.io/pp/install.html
- If using VSCode, install ROOT File viewer extension to easily view generated ROOT files.

Usage instructions:

- Clone this git repo:  
    `git clone https://github.com/deepaksamuel/cms-model.git`

- Create a folder named `build` inside the cloned repo folder `cms-model`

- Make sure ROOT and Geant4 environment variables are set by sourcing the relevant files. For instance, on my computer, root is installed in `~/software/root` and I enable ROOT using this command on the terminal:  

`source ~/software/root/install/bin/thisroot.sh`

and Geant4 is installed at `software/g4/4.11.1/` and I enable Geant4 using:

`source ~/software/g4/4.11.1/install/bin/geant4.sh`

I suggest adding the above two commands in your `.bashrc` file so that you dont have to repeat them.

- To build the software, run the following commands in sequence, on your terminal, after you are inside the `cms-model` folder
    - cd `build`
    - cmake ../
    - make  
Do remember, that whenever you make changes to your code, you need to run the `make` command. If not, you will be running the old binaries. 

 - If your compiled your code without errors, you should find the file named `serc19_cmsmodel`. To run the same: 
    - ./serc19_cmsmodel

- You should see a output screen:

![Geant4 Qt user interface showing the detector](img/ui.png)

At the bottom of the screen, you can see an input field called `session` in which, type the following command:
    - /run/beamOn 1
You should see a single particle being shot and few tracks. 

- If the graphics is not clear, please try this following commands:

    - `export QT_QPA_PLATFORM=xcb`
    - `export LIBGL_ALWAYS_SOFTWARE=1`
    - `./serc19_cmsmodel`

and if now the graphics is clear,  try issuing the `/run/beamOn 1` command again. 
- Once the `beamOn` command is sucessful, inside the `build` folder, you should find a ROOT file created with the name test_run0.root.

    - If you have installed the VSCode extension for ROOT files, clicking on the .root file will show you its branches and the histograms. Clicking on the histograms, graphs will display them directly on the VSCode window. 

Should you have any questions, please do not hesitate to write to deepaksamuel@cuk.ac.in
    
