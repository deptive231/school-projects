
import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.FlowLayout;
import java.awt.Font;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import javax.swing.BoxLayout;
import javax.swing.JButton;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JOptionPane;
import javax.swing.JPanel;
import javax.swing.JTextArea;
import javax.swing.JTextField;

public class WordAnalyzerFrame extends JFrame implements ActionListener {

    ////intializing /declarations of global variables and objects
    
    private WordAnalyzer analyzer = new WordAnalyzer();//create a wordAnalyzer object
    //main panels
    JPanel framePanel = new JPanel(new BorderLayout());

    //subpanels
    JPanel titlePanel = new JPanel(new FlowLayout());//nroth
    JPanel wordsPanel = new JPanel(new BorderLayout());//west
    JPanel mainPanel = new JPanel(new BorderLayout());//center/south will have to panels in it

    //sub sub panels
    JPanel textFieldPanel = new JPanel();
    JPanel resultPanel = new JPanel(new BorderLayout());

    //button, labels w/ textfield
    JLabel titleLabel = new JLabel("WORD ANALYZER");

    JButton enterButton = new JButton("ENTER");

    JLabel wordNumber = new JLabel("Enter Number of Words below");
    JTextField numberField = new JTextField();

    JLabel wordsInput = new JLabel("Input words below");
    JTextField wordField = new JTextField();

    JLabel letterInput = new JLabel("Enter starting character below");
    JTextField letterField = new JTextField();

    JLabel lengthInput = new JLabel("Enter Minimum Length below");
    JTextField lengthField = new JTextField();

    JLabel results = new JLabel("             RESULTS");
    JTextArea resultText = new JTextArea();
    JTextArea userWords = new JTextArea();

    //other variables we need
    int minLength;
    char firstChar;
    String[] desiredLength;
    String[] desiredLetter;

    //constructor
    public WordAnalyzerFrame() {
        //this. instead of JFrame object name since we extend JFrame
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setTitle("Word Analyzer");
        this.setLayout(new BorderLayout());
        this.setSize(750, 750);

        //display initializations, like panels colors,alignments, buttons, opacity and enabling
        //grouped by relation
        titlePanel.setOpaque(false);
        titlePanel.setPreferredSize(new Dimension(750, 75));
        titleLabel.setForeground(Color.WHITE);
        titleLabel.setFont(new Font(null, Font.BOLD, 50));
        titlePanel.add(titleLabel);

        enterButton.setFocusable(false);
        enterButton.addActionListener(this);
        enterButton.setEnabled(false);

        titlePanel.add(enterButton);
        wordsPanel.setOpaque(false);
        wordsPanel.setPreferredSize(new Dimension(250, 675));

        textFieldPanel.setPreferredSize(new Dimension(500, 150));
        textFieldPanel.setLayout(new BoxLayout(textFieldPanel, BoxLayout.Y_AXIS));
        textFieldSetup();//void method to deculuter
        mainPanel.setOpaque(false);
        mainPanel.add(textFieldPanel, BorderLayout.NORTH);

        resultPanelSetup();//void method to deculuter
        mainPanel.add(resultPanel, BorderLayout.CENTER);

        wordsPanelSetup();//void method to deculuter

        framePanel.setBackground(new Color(0, 110, 100));
        framePanel.add(titlePanel, BorderLayout.NORTH);
        framePanel.add(wordsPanel, BorderLayout.WEST);
        framePanel.add(mainPanel, BorderLayout.CENTER);
        this.add(framePanel);
        this.setVisible(true);
    }

    // 3 void methods to deculutter the cosntructor
    //sets up wordPanel things
    private void wordsPanelSetup() {
        wordsPanel.setOpaque(true);
        JLabel title = new JLabel("  Entered Words:");
        title.setForeground(Color.white);
        title.setFont(new Font(null, 0, 15));
        userWords.setOpaque(false);
        userWords.setEditable(false);
        userWords.setForeground(Color.white);
        wordsPanel.setOpaque(false);
        wordsPanel.add(title, BorderLayout.NORTH);
        wordsPanel.add(userWords, BorderLayout.CENTER);
    }

    //sets up results panel things
    private void resultPanelSetup() {
        resultPanel.setOpaque(false);
        results.setFont(new Font(null, Font.BOLD, 40));
        results.setForeground(Color.white);
        resultText.setEditable(false);
        resultText.setLineWrap(true);
        resultText.setForeground(Color.white);
        resultText.setOpaque(false);
        resultPanel.add(results, BorderLayout.NORTH);
        resultPanel.add(resultText, BorderLayout.CENTER);
    }

    //sets up text field things
    public void textFieldSetup() {
        numberField.setMaximumSize(new Dimension(500, 25));
        numberField.setOpaque(false);
        numberField.setForeground(Color.WHITE);
        numberField.addActionListener(this);

        wordField.setMaximumSize(new Dimension(500, 25));
        wordField.setOpaque(false);
        wordField.setForeground(Color.WHITE);
        wordField.setEnabled(false);
        wordField.addActionListener(this);

        lengthField.setMaximumSize(new Dimension(500, 25));
        lengthField.setOpaque(false);
        lengthField.setForeground(Color.WHITE);
        lengthField.setEnabled(false);
        lengthField.addActionListener(this);

        letterField.setMaximumSize(new Dimension(500, 25));
        letterField.setOpaque(false);
        letterField.setForeground(Color.WHITE);
        letterField.setEnabled(false);
        letterField.addActionListener(this);

        wordNumber.setForeground(Color.white);
        wordsInput.setForeground(Color.white);
        letterInput.setForeground(Color.white);
        lengthInput.setForeground(Color.white);

        //add all textfields as well as labels to the right panel and align them in the center
        textFieldPanel.setOpaque(false);
        textFieldPanel.add(wordNumber);
        wordNumber.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(numberField);
        numberField.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(wordsInput);
        wordsInput.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(wordField);
        wordField.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(letterInput);
        letterInput.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(letterField);
        letterField.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(lengthInput);
        lengthInput.setAlignmentX(CENTER_ALIGNMENT);
        textFieldPanel.add(lengthField);
        lengthField.setAlignmentX(CENTER_ALIGNMENT);
    }

    //actions to do when a button is selected or information is entered in a text field
    @Override
    public void actionPerformed(ActionEvent e) {
        //for each user input of the text field
        //we will try the input if we get an error
        //we display the error in a joption pane
        if (e.getSource() == numberField) {
            try {
                int size = Integer.parseInt(numberField.getText().trim());
                if (size < 1) {
                    throw new NumberFormatException();
                }
                //disable this texfield enable the enxt one and repaint
                analyzer.setSize(size);//set size of the words array for our object
                wordField.setEnabled(true);
                numberField.setEnabled(false);
                mainPanel.revalidate();
                mainPanel.repaint();
            } catch (NumberFormatException nfe) {
                JOptionPane numberFieldError = new JOptionPane();
                numberFieldError.showMessageDialog(this, "Invalid Input", "Error", JOptionPane.ERROR_MESSAGE);
            }
        }

        if (e.getSource() == wordField) {
            try {
                String recentInput = wordField.getText();
                if (recentInput.isBlank()) {
                    throw new IllegalArgumentException("Words can't be empty");
                }
                for (char l : recentInput.toCharArray()) {
                    if (Character.isDigit(l)) {
                        throw new IllegalArgumentException("Words can't have numbers");
                    }
                }
                //add the entered value to the side bar 
                //if its our last input disable this text field
                //enable the next one and repaint
                analyzer.addWord(recentInput);//add the word to the array in word analyzer
                userWords.append(recentInput);
                userWords.append("\n");
                wordField.setText("");
                mainPanel.revalidate();
                mainPanel.repaint();
                if ((analyzer.getIndex()) == analyzer.getSize()) {
                    letterField.setEnabled(true);
                    wordField.setEnabled(false);
                }
            } catch (IllegalArgumentException iae) {
                JOptionPane wordFieldError = new JOptionPane();
                wordFieldError.showMessageDialog(this, iae, "Error", JOptionPane.ERROR_MESSAGE);

            }
        }

        if (e.getSource() == letterField) {
            try {
                String forCoversion = letterField.getText();
                if (forCoversion.isBlank()) {
                    throw new IllegalArgumentException("Enter a letter");
                }
                if (forCoversion.length() > 1) {
                    throw new IllegalArgumentException("Enter a character not a word");
                }
                if (Character.isDigit(forCoversion.charAt(0))) {
                    throw new IllegalArgumentException("Enter a character not a number");
                }
                //disable this textfield enable the next
                //and store the character the user entered
                //and repaint since somethings changed
                firstChar = forCoversion.charAt(0);
                lengthField.setEnabled(true);
                letterField.setEnabled(false);

                mainPanel.revalidate();
                mainPanel.repaint();
            } catch (IllegalArgumentException iae) {
                JOptionPane letterFieldError = new JOptionPane();
                letterFieldError.showMessageDialog(this, iae, "Error", JOptionPane.ERROR_MESSAGE);

            }

        }
        if (e.getSource() == lengthField) {
            try {
                minLength = Integer.parseInt(lengthField.getText());
                if (minLength < 1) {
                    throw new NumberFormatException();
                }
                //disable this textfield enable the enter button
                //and store the character the user entered and repaint since somethings changed
                lengthField.setEnabled(false);
                enterButton.setEnabled(true);
                mainPanel.revalidate();
                mainPanel.repaint();
            } catch (NumberFormatException nfe) {
                JOptionPane numberFieldError = new JOptionPane();
                numberFieldError.showMessageDialog(this, "Invalid Input", "Error", JOptionPane.ERROR_MESSAGE);

            }
        }
        //if enter button is pressed then
        if (e.getSource() == enterButton) {
            //run the analyzer methods with the stored 
            //values for character and legnth, set returned value equal to arrays
            //use enchanced for loop to display the results in the results text field
            //repaint sicne something changed
            enterButton.setEnabled(false); //disable it
            desiredLength = analyzer.getLongWords(minLength);
            desiredLetter = analyzer.getWordsStartingWith(firstChar);
            resultText.append("\n---Words that start with '" + firstChar + "'---\n");
            for (String word : desiredLetter) {
                resultText.append(word + "\n");
            }
            resultText.append("\n---Words with length >=" + minLength + "---\n");
            for (String word : desiredLength) {
                resultText.append(word + "\n");
            }
            mainPanel.revalidate();
            mainPanel.repaint();
        }

    }

}
