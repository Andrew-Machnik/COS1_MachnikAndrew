# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## [ COS1 - Project and Portfolio 1: Computer Science ]

- **[ Andrew Machnik ]**
- **[ 11/30/2026]**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- cls : Clear the Screen
- pwd : Print the "Working Directory"
- ls : List files and folders
- ls -a : List files and folders, including invisible files
- ls -lah : List all files and folders, in human readable form
- cd : Change directory
- cd / : Change directory, go to root directory
- cd ~ : Change directory and go to user home directory
- cd .. : Change directory, go up one folder level
- cd ../.. : Change directory, go up two folder levels
- cd ~/Desktop : Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

When I dragged my COS1 folder into the terminal, it automatically filled in the file path. After pressing ENTER, my working directory changed to that folder. It's a lot easier than typing the entire path myself.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

- Local Version Control
- Centralized Version Control
- Distributed Version Control

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- git clone URL : Clone a repository
- git config --global user.name "Your Name" : Set-up a global user name
- git config -- global user.email "Your Email": Set-up a global email address (to match my GitHub account email)
- git status : Shows the current state of your directory and staging area
- git add -u : Add modified files to the next commit
- git commit -m "Message" : Make a commit with a new message
- git log : Show my commit history
- git --help : Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

To connect GitHub using HTTPS, I would open my repo on GitHub, click Code button, select HTTPS, and then copy the URL. I would then open Git Bash, navigate to the folder where I want to store my project, and use git clone with the copied URL. If authentication is required, I would sign in through the browser. Once the repo is cloned, I can use cd to enter the project folder and git remote -v to verify connection.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
  .gitignore file tells Git which untracked files and folders it should ignore. This helps keep unnecessary files, temp files, and personal settings out of the repository.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
  The .DS_Store file is automatically created by macOS to store folder display settings. It has nothing to do with the actual project.

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
  I would add the .vs folder because I use Visual Studio for my C++ projects. This folder contains local settings and temp files that Visual Studio generates. These files aren't necessary for other developers to build or work on my project.

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

I found the Git and GitHub documentation helpful because it explains the individual commands and what they do. I've been using VS to commit and push changes throughout my project, so learning the Terminal commands helps me understand the process behind the scenes. I also use a lot of them in Visual Studio Code when I code outside of class.

**Terminal Commands**  
https://www.gnu.org/software/bash/manual/

**Three Types of Version Control**  
https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control

**Git Commands**  
https://git-scm.com/docs

**Connecting to GitHub using Terminal**  
https://docs.github.com/en/repositories/creating-and-managing-repositories/cloning-a-repository

**Using .gitignore and Why it's Important**  
https://docs.github.com/en/get-started/git-basics/ignoring-files
