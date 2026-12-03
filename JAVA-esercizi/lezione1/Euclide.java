public class Euclide{
    public static void main(String[] args){
        int a = 13, b = 39, count = 0;

        if(a <= 0 || b <= 0) System.out.printf("Valori Errati!\n");
        else{
            System.out.printf("L'm.c.d tra: %d e %d è: ", a, b);

            while(a != b){
                if(a > b) a = a - b;
                else b = b - a;
                count++;
            }

            System.out.printf("%d\n", a);
            System.out.printf("Numero di iterazioni eseguite: %d\n", count);
        }
    }
}