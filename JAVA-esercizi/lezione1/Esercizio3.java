import java.util.Scanner;

public class Esercizio3{
    public static int sommatoria(int n){
        int sum = 0;
        for(; n > 0; n--){
            sum += n;
        }
        return sum;
    }

    public static void main(String[] args){
        int n;
        Scanner scan = new Scanner(System.in);
    
        do{
            System.out.printf("Inserisci un numero intero positivo: ");
            n = scan.nextInt();
        }while(n < 1);

        System.out.printf("Sommatoria di %d è: %d\n", n, sommatoria(n));
        System.out.printf("Sommatoria di %d è: %d\n", n, (n*(n+1))/2);
    }
}