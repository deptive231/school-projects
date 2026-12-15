
import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Font;
import java.awt.GridBagConstraints;
import java.awt.GridBagLayout;
import java.awt.Insets;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import javax.swing.JComboBox;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JPanel;

public class SeatsFrame extends JFrame implements ActionListener {
    //intializing /declarations of global variables and objects

    //panels and subpanels
    JPanel mainPanel = new JPanel(new BorderLayout());
    JPanel boxPanel = new JPanel();
    JPanel titlePanel = new JPanel();
    JPanel gridPanel = new JPanel();

    //labels and comboboxes
    JLabel titleLabel = new JLabel("Seat Arrangement Generator");
    JLabel rowLabel = new JLabel("Rows: ");
    JLabel columnLabel = new JLabel("Column: ");
    JLabel gridLabel;
    JComboBox AlphabetBox;//called alphabet but for rows
    JComboBox NumberBox;//called number but for columns

    //numbers that aid in priting the rows and columsn
    int alphaIndex = -1;
    int numberIndex = -1;
    //character array 
    char[] alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ".toCharArray();

    //constructor
    public SeatsFrame() {
        //this. instead of JFrame object name since we extend JFrame
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setTitle("Seat Arrangement Generator");
        this.setLayout(new BorderLayout());
        this.setSize(1000, 1000);

        //display initializations, like panels colors,alignments, buttons, opacity and enabling
        //grouped by relation
        titleLabel.setFont(new Font(null, Font.BOLD, 50));
        titleLabel.setForeground(Color.white);
        titlePanel.add(titleLabel);
        titlePanel.setOpaque(false);

        Integer[] number = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26};
        NumberBox = new JComboBox(number);
        NumberBox.addActionListener(this);
        AlphabetBox = new JComboBox(number);
        AlphabetBox.addActionListener(this);

        rowLabel.setForeground(Color.white);
        columnLabel.setForeground(Color.WHITE);

        boxPanel.add(rowLabel);
        boxPanel.add(AlphabetBox);
        boxPanel.add(columnLabel);
        boxPanel.add(NumberBox);
        boxPanel.setOpaque(false);

        //add them to main panel
        mainPanel.setBackground(new Color(75, 0, 130));
        mainPanel.add(titlePanel, BorderLayout.NORTH);
        mainPanel.add(boxPanel, BorderLayout.CENTER);

        //add main panel to the jframe 
        this.add(mainPanel);
        this.setVisible(true);
    }

    //method that builds the grid based on rows and columns chosen by user with combo box
    public void buildGrid(int rows, int cols) {
        gridPanel.removeAll();//remove what was before
        gridPanel.setLayout(new GridBagLayout());
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(2, 5, 2, 5);//sets the size between each element in the grid

        //nested for loop to add the elements to the grid with proper letter and number value
        for (int x = 0; x < rows; x++) {
            for (int i = 1; i <= cols; i++) {
                JLabel label = new JLabel(alphabet[x] + "" + i);
                label.setForeground(Color.white);
                gbc.gridx = i - 1;
                gbc.gridy = x;
                gridPanel.add(label, gbc);
            }
        }
        //lets frame now somethings changed and to repaint
        gridPanel.revalidate();
        gridPanel.repaint();
        gridPanel.setOpaque(false);

        //adds the panel to the center of the main panel and reevaluates
        mainPanel.add(gridPanel, BorderLayout.CENTER);
        mainPanel.revalidate();
        mainPanel.repaint();

        //re enabled the combo boxes but set the index values to -1 
        //to ensure both inputs are entered before priting a grid
        AlphabetBox.setEnabled(true);
        NumberBox.setEnabled(true);
        alphaIndex = -1;
        numberIndex = -1;
    }

    //actions to do when a value for a combo box is selected
    @Override
    public void actionPerformed(ActionEvent e) {
        //if its the alphabet box
        if (e.getSource() == AlphabetBox) {
            //set alphaindex to chosen value and disable the box
            alphaIndex = (int) AlphabetBox.getSelectedItem();
            AlphabetBox.setEnabled(false);
        }
        //if its the number box
        if (e.getSource() == NumberBox) {
            //set number index to chosen value and disable the box
            numberIndex = (int) NumberBox.getSelectedItem();
            NumberBox.setEnabled(false);
        }
        //if both index's aren't -1 then build the grid by calling the function
        if (alphaIndex != -1 && numberIndex != -1) {
            buildGrid(alphaIndex, numberIndex);
        }

    }

}
