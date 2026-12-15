import java.util.Scanner;

public class Player{
    Scanner input = new Scanner(System.in);
    String pName;
    int score=0;
    String summary;
    public int getPlayers(){
        System.out.print("How many players ?:");
        return input.nextInt();
    }
    public void getName(int playerNumber){
        System.out.print("Enter player "+playerNumber+" name: ");
        pName=input.nextLine();
    }
    public int getScore(){
        return score;
    }
    public void printScore(){
        System.out.println(pName+ " : "+ score);
    }


}