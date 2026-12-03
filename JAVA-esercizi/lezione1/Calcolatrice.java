import java.util.Scanner;

public class Calcolatrice{
    public static double somma(double a, double b) {return a+b;}
    public static double sottrazione(double a, double b) {return a-b;}
    public static double moltiplicazione(double a, double b) {return a*b;}

    public static void main(String[] args){
        double a, b; a=b=0;
        int scelta;
        boolean flag = false;
        Scanner scan = new Scanner(System.in);

        do{
            do{
                System.out.printf("0. Inserisci i numeri.\n");
                System.out.printf("1. Adddizione.\n");
                System.out.printf("2. Sottrazione.\n");
                System.out.printf("3. Moltiplicazione.\n");
                System.out.printf("4. Divisione.\n");
                System.out.printf("5. Esci.\n");
                System.out.printf("> ");
                scelta = scan.nextInt();
            }while(scelta > 5 || scelta < 0);

            switch(scelta){
                case 5:
                    return;
                case 4:
                    if(!flag){
                        System.out.printf("Inserire gli operandi!\n");
                    }else{
                        if(b != 0) System.out.printf("Risultato: %f\n", a/b);
                        else System.out.printf("Il secondo numero deve essere diverso da 0\n");
                    }
                    break;
                case 3:
                    if(!flag) System.out.printf("Inserire gli operandi!\n");
                    else System.out.printf("Risultato: %f\n", moltiplicazione(a, b));
                    break;
                case 2:
                    if(!flag) System.out.printf("Inserire gli operandi!\n");
                    else System.out.printf("Risultato: %f\n", sottrazione(a, b));
                    break;
                case 1:
                    if(!flag) System.out.printf("Inserire gli operandi!\n");
                    else System.out.printf("Risultato: %f\n", somma(a, b));
                    break;
                case 0:
                    System.out.printf("Inserisci un numero: ");
                    a = scan.nextDouble();
                    System.out.printf("Inserisci un numero: ");
                    b = scan.nextDouble();
                    flag = true;
                    break;
            }
        }while(scelta != 5);
        

    }
}