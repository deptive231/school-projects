import java.util.Scanner;

public class Game {
    
    Scanner input = new Scanner(System.in);
    
    int score;
    String summary="";
    public int getQuestions(){
        System.out.println("How many questions?");
     
        return input.nextInt();

    }
    public int menu(){
        System.out.println("\n====Game Menu====");    
        System.out.println("1) Make a Wish\n2) No Mistakes\n3) Third of a cat (3 lives)\n4) Time Trial");
        System.out.println("Choose a mode: ");
        return input.nextInt();
    }
    public int timeLimit(){
        System.out.println("Enter time limit (seconds): ");
        return input.nextInt();
    }
    public void generateAddQuestion()
    {
        int num1 = (int)(Math.random() * 20) ; 
        int num2 = (int)(Math.random() * 20) ; 
        
        System.out.println("What is "+num1+" + "+num2+"?"); 
        
        int userAnswer = input.nextInt();
        
        int actualAnswer = num1 + num2;
        
        if(actualAnswer == userAnswer){ 
            score++;
        }
        
        summary +="\n"+ num1+" + "+num2+" = "+userAnswer+ " : "+(actualAnswer == userAnswer);
          
    }
    public void generateSubQuestion()
    {
        int num1 = (int)(Math.random() * 20) ;
        int num2 = (int)(Math.random() * 20) ; 
        if(num1<num2)
        {
            int temp= num2;
            num2=num1;
            num1=temp;

        }
        System.out.println("What is "+num1+" - "+num2+"?"); 
        
        int userAnswer = input.nextInt();
        
        int actualAnswer = num1 - num2;
        
        if(actualAnswer == userAnswer)score++;
  
        
        summary +="\n"+ num1+" - "+num2+" = "+userAnswer+ " : "+(actualAnswer == userAnswer);   
    }
    public void generateMulQuestion()
    {
        int num1 = (int)(Math.random() * 20) ; 
        int num2 = (int)(Math.random() * 20) ;
        System.out.println("What is "+num1+" * "+num2+"?");
        
        int userAnswer = input.nextInt();
        
        int actualAnswer = num1 * num2;
        
        if(actualAnswer == userAnswer) score++;
        
        summary +="\n"+ num1+" * "+num2+" = "+userAnswer+ " : "+(actualAnswer == userAnswer);   
    }
    public void generateDivQuestion()
    {
        int num1 =(int)(Math.random() * 20); 
        int num2 = (int)(Math.random() * 10)+1 ;
        System.out.println("What is "+num1+" / "+num2+"?"); 
        
        double userAnswer = Math.round(input.nextDouble()*100.0)/100.0;
        
        double actualAnswer = Math.round(((double)num1 / (double)num2)*100.0)/100.0;
        
        if(actualAnswer == userAnswer)  score++;
    
        
        summary +="\n"+num1+" / "+num2+" = "+userAnswer+ " : "+(actualAnswer == userAnswer);   
    
    }
    
    public void displaySummary(int mode2){
        System.out.println("Score: "+score);
        if (mode2!=2)System.out.println("Summary:"+summary+"\n");
    }

}


