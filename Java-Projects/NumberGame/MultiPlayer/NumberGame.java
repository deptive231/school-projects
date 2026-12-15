import java.util.Arrays;
import java.util.Scanner;
public class NumberGame {

    public static void main(String[] args) {
        Game ob = new Game();
        int gameMode = ob.menu();//gets mode   

        Scanner input = new Scanner(System.in);
        System.out.print("How many players ?: ");//get player
        int playerNumber =  input.nextInt();

        Player[] players= new Player[playerNumber];
        for (int i=0;i<playerNumber;i++)players[i]=new Player();
        int maxTime=0;
        int operation = 0;
        int questions=0;
        int questionsAnswered=0;
        for(int x =0; x<playerNumber;x++)  {
            players[x].getName(x+1);
            long startTime = System.currentTimeMillis();
            int scoreWatch = 0;
            switch (gameMode) {
                case 1:
                    if(x==0) questions= ob.getQuestions(); //gets questions  
                    for (int i = 0; i < questions; i++) {
                        operation = (int) (Math.random() * 4);
                        switch (operation) {
                            case 0 ->
                                ob.generateAddQuestion();
                            case 1 ->
                                ob.generateSubQuestion();
                            case 2 ->
                                ob.generateMulQuestion();
                            case 3 ->
                                ob.generateDivQuestion();
                            default ->
                                ob.generateAddQuestion();
                        }
                    }
                    break;
                case 2:
                    while (true) {
                        scoreWatch = ob.score;
                        operation = (int) (Math.random() * 4);
                        switch (operation) {
                            case 0 ->
                                ob.generateAddQuestion();
                            case 1 ->
                                ob.generateSubQuestion();
                            case 2 ->
                                ob.generateMulQuestion();
                            case 3 ->
                                ob.generateDivQuestion();
                            default ->
                                ob.generateAddQuestion();
                        }
                        if (scoreWatch == ob.score) {
                            break;
                        }
                    }
                    break;
                case 3:
                    int wrong = 0;
                    while (true) {
                        System.out.println("Lives: " + (3 - wrong));
                        scoreWatch = ob.score;
                        operation = (int) (Math.random() * 4);
                        switch (operation) {
                            case 0 ->
                                ob.generateAddQuestion();
                            case 1 ->
                                ob.generateSubQuestion();
                            case 2 ->
                                ob.generateMulQuestion();
                            case 3 ->
                                ob.generateDivQuestion();
                            default ->
                                ob.generateAddQuestion();
                        }
                        if (scoreWatch == ob.score) {
                            wrong++;
                        }
                        if (wrong == 3) {
                            break;
                        }
                    }
                    System.out.println("Lives exhausted!");
                    break;
                case 4:
                    if(x==0)maxTime = ob.timeLimit() * 1000;
                    long time = System.currentTimeMillis();
                    while (System.currentTimeMillis() - time < maxTime) {
                        operation = (int) (Math.random() * 4);
                        switch (operation) {
                            case 0 ->
                                ob.generateAddQuestion();
                            case 1 ->
                                ob.generateSubQuestion();
                            case 2 ->
                                ob.generateMulQuestion();
                            case 3 ->
                                ob.generateDivQuestion();
                            default ->
                                ob.generateAddQuestion();
                        }
                        questionsAnswered++;
                    }
                    System.out.println("Time's up!");
                    break;
                default:
                    System.out.println("Un reachable error");
                    break;
            }
            long endTime = System.currentTimeMillis();

            long totalTime = (endTime - startTime) / 1000;
            
            System.out.println("-- Results--");
            if(gameMode==4)System.out.println("Questions answered: "+ questionsAnswered);
            if (gameMode != 4&& gameMode!=3) 
            System.out.println("\nTime Taken : " + totalTime + " seconds");
            if (gameMode!=2) ob.displaySummary(0);
            else ob.displaySummary(2);
            
            players[x].score=ob.score;
            players[x].summary=ob.summary;
            ob.score=0;
            ob.summary="";
        }
        System.out.println("-- Leaderboard (Score Only)--");
        Arrays.sort(players, (a,b) ->{
            return Integer.compare(b.score,a.score);
        });
        for(int x=0;x<players.length;x++)players[x].printScore();//print all score
    }
}
