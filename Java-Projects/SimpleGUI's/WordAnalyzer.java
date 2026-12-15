//taken from lab 5 with slight modifications

public class WordAnalyzer {

    //private array and global index value
    private String[] words;
    private int index = 0;

    //setters
    public void addWord(String word) {
        words[index] = word;
        index++;
    }

    public void setSize(int size) {
        words = new String[size];
    }

    //getters
    public int getSize() {
        return words.length;
    }

    public int getIndex() {
        return index;
    }

    //get words with a length equal or greater then minLength
    public String[] getLongWords(int minLength) {
        if (words == null) {
            return null;
        }
        //track how many element are greater or equal to minLength
        int size = 0;
        for (String word : words) {
            if (word.length() >= minLength) {
                size++;
            }
        }
        //if none of them do then return this
        if (size == 0) {
            return new String[]{"No words with a size equal or greater was found"};
        }
        //create a new array with size of size and add all the proper words to it
        String[] newArray = new String[size];
        size = 0;
        for (int x = 0; x < words.length; x++) {
            if (words[x].length() >= minLength) {
                newArray[size++] = words[x];
            }
        }

        return newArray;
    }

    //gets all the words that start with the desired character
    public String[] getWordsStartingWith(char ch) {
        char chLow = Character.toLowerCase(ch); //make it lower case if it wasn't already
        //if its empty return nothing
        if (words == null) {
            return null;
        }
        //loop through the array and count how may words start with the wanted character 
        int size = 0;
        for (String word : words) {
            if (word.toLowerCase().charAt(0) == chLow) {
                size++;
            }
        }
        //if we find no words return a message
        if (size == 0) {
            return new String[]{"No matching words found"};
        }
        //if we did then add them all to a new arrray with size of size
        String[] newArray = new String[size];
        size = 0;
        for (int x = 0; x < words.length; x++) {
            if (words[x].toLowerCase().charAt(0) == chLow) {
                newArray[size++] = words[x];
            }
        }
        return newArray;
    }
}
