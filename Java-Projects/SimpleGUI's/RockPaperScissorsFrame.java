
import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.FlowLayout;
import java.awt.Font;
import java.awt.GridBagLayout;
import java.awt.GridLayout;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.util.Random;
import javax.swing.ImageIcon;
import javax.swing.JButton;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JPanel;
import javax.swing.SwingConstants;

public class RockPaperScissorsFrame extends JFrame implements ActionListener {

    //intializing /declarations of global variables and objects
    //buttons
    private JButton rockButton = new JButton();
    private JButton paperButton = new JButton();
    private JButton scissorsButton = new JButton();
    private JButton quitButton;
    private JButton startButton;

    //panels and subpanels
    private JPanel mainPanel;
    private JPanel titlePanel;
    private JPanel innerPanel;
    private JPanel buttonPanel;
    private JPanel outputPanel;
    private JPanel startPanel;

    //jlabels
    private JLabel titleLabel = new JLabel("Rock Paper Scissors!", SwingConstants.CENTER);
    private JLabel computerPlayedLabel;
    private JLabel outputLabel;

    //icons
    ImageIcon rockIcon = new ImageIcon("RockIcon.png");
    ImageIcon paperIcon = new ImageIcon("PaperIcon.png");
    ImageIcon scissorIcon = new ImageIcon("ScissorIcon.png");

    //score variables
    private double computerWins = 0;
    private double userWins = 0;

    //constructor
    public RockPaperScissorsFrame() {
        //this. instead of JFrame object name since we extend JFrame
        this.setTitle("🪨Rock 📜Paper ✂️Scissors Game");
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new BorderLayout());
        this.setFocusable(false);
        this.setSize(750, 750);

        //initializing them as objects with the proper layout
        mainPanel = new JPanel(new BorderLayout());
        buttonPanel = new JPanel(new GridLayout(1, 3, 10, 10));
        innerPanel = new JPanel(new GridLayout(2, 1, 0, 20));
        titlePanel = new JPanel(new FlowLayout());
        outputPanel = new JPanel(new GridBagLayout());

        //display initializations, like colors,alignments, buttons, opacity and enabling
        //grouped by relation
        mainPanel.setBackground(new Color(30, 50, 100));

        innerPanel.setOpaque(false);
        titleLabel.setForeground(Color.white);
        titleLabel.setFont(new Font(null, 0, 50));

        quitButton = new JButton("QUIT");
        quitButton.setFocusable(false);
        quitButton.addActionListener(this);
        quitButton.setOpaque(true);
        quitButton.setEnabled(false);

        titlePanel.add(titleLabel);
        titlePanel.add(quitButton);
        titlePanel.setOpaque(false);

        outputPanel.setOpaque(false);

        startPanel = new JPanel(new FlowLayout(FlowLayout.CENTER, 0, 250));
        startPanel.setBackground(new Color(30, 50, 100));
        startButton = new JButton("START!");
        startButton.setFocusable(false);
        startButton.addActionListener(this);
        startButton.setPreferredSize(new Dimension(200, 50));
        startPanel.add(startButton);

        computerPlayedLabel = new JLabel();
        outputLabel = new JLabel();
        computerPlayedLabel.setForeground(Color.WHITE);
        outputLabel.setForeground(Color.WHITE);
        computerPlayedLabel.setFont(new Font(null, Font.BOLD, 28));
        outputLabel.setFont(new Font(null, Font.BOLD, 28));

        computerPlayedLabel.setHorizontalAlignment(SwingConstants.CENTER);
        computerPlayedLabel.setHorizontalTextPosition(SwingConstants.CENTER);
        computerPlayedLabel.setVerticalTextPosition(SwingConstants.BOTTOM);
        outputLabel.setHorizontalAlignment(SwingConstants.CENTER);

        //adding subpanels to panels and adding panels to main panel
        innerPanel.add(computerPlayedLabel);
        innerPanel.add(outputLabel);
        outputPanel.add(innerPanel);

        mainPanel.add(startPanel, BorderLayout.CENTER);
        mainPanel.add(titlePanel, BorderLayout.NORTH);

        //void methods to declutter constructor
        setGameButtons();
        addButtons();

        this.add(mainPanel);
        this.setVisible(true);
    }

    //actions to do when a button is pressed
    @Override
    public void actionPerformed(ActionEvent e) {

        if (e.getSource() == startButton) {
            //turn everything on
            buttonPanel.setVisible(true);
            mainPanel.remove(startPanel);
            mainPanel.add(outputPanel, BorderLayout.CENTER);
            startButton.setEnabled(false);
            quitButton.setEnabled(true);
            mainPanel.revalidate();
            mainPanel.repaint();

        }

        if (e.getSource() == rockButton) {
            //user played rock so call gamelogic with 0
            gameLogic(0);
        }
        if (e.getSource() == paperButton) {
            //user played rock so call gamelogic with 1
            gameLogic(1);

        }
        if (e.getSource() == scissorsButton) {
            //user played rock so call gamelogic with 2
            gameLogic(2);

        }
        if (e.getSource() == quitButton) {
            //user entered quit so open SeatsFrame since they are a apart of the same lab and dispose this frame
            new SeatsFrame();
            this.dispose();
        }
    }

    //method for game logic uses nested switches 
    public void gameLogic(int userPlayed) {

        outputLabel.setText("Result: ");
        Random random = new Random();
        int randomInt = random.nextInt(3);//0=rock 1=paper 2=scissors
        //our main switch is based on what the computer plays through random geneartion
        switch (randomInt) {
            case 0 -> {//computer played rock
                computerPlayedLabel.setIcon(rockIcon);
                computerPlayedLabel.setText("Computer Played...ROCK");
                switch (userPlayed) {
                    case 0 -> {// user played rock
                        computerWins += 0.5;
                        userWins += 0.5;
                        outputLabel.setText("Result: Tie! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                    case 1 -> {// user played paper
                        userWins += 1;
                        outputLabel.setText("Result: You win! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                    default -> {// user played scissors
                        computerWins += 1;
                        outputLabel.setText("Result: You lost! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                }
            }
            case 1 -> {//computer played paper
                computerPlayedLabel.setIcon(paperIcon);
                computerPlayedLabel.setText("Computer Played...PAPER");
                switch (userPlayed) {
                    case 0 -> {// user played rock
                        computerWins += 1;
                        outputLabel.setText("Result: You lost! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                    case 1 -> {// user played paper
                        computerWins += 0.5;
                        userWins += 0.5;
                        outputLabel.setText("Result: Tie! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                    default -> {// user played scissors
                        userWins += 1;
                        outputLabel.setText("Result: You win!  Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                }
            }
            default -> {//computer played scissors
                computerPlayedLabel.setIcon(scissorIcon);
                computerPlayedLabel.setText("Computer Played...SCISSORS");
                switch (userPlayed) {
                    case 0 -> {// user played rock
                        userWins += 1;
                        outputLabel.setText("Result: You win! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                    case 1 -> {// user played paper
                        computerWins += 1;
                        outputLabel.setText("Result: You lost! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                    default -> {// user played scissors
                        computerWins += 0.5;
                        userWins += 0.5;
                        outputLabel.setText("Result: Tie! Computer Score: " + computerWins + " | Your Score: " + userWins);
                    }
                }
            }
        }
    }

    //add action lisnters to each button, give them their proper
    //icon, and gset focusable false to get rid of the ugly borders
    private void setGameButtons() {
        rockButton.setFocusable(false);
        rockButton.addActionListener(this);
        rockButton.setIcon(rockIcon);

        paperButton.setFocusable(false);
        paperButton.addActionListener(this);
        paperButton.setIcon(paperIcon);

        scissorsButton.setFocusable(false);
        scissorsButton.addActionListener(this);
        scissorsButton.setIcon(scissorIcon);
    }

    //add buttons to our button panel that's south, set opaque to false to improve UI design
    private void addButtons() {
        buttonPanel.setOpaque(false);
        buttonPanel.add(rockButton);
        buttonPanel.add(paperButton);
        buttonPanel.add(scissorsButton);
        buttonPanel.setVisible(false);
        mainPanel.add(buttonPanel, BorderLayout.SOUTH);
    }

}
