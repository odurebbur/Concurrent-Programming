public class Main {
    public static void main(String[] args) {
        if (args.length != 1) {
            throw new IllegalArgumentException("The program takes one argument. The number of students.\n");
        }
        int n = Integer.parseInt(args[0]);
 
        Client[] students = new Client[n];
 
        for (int i = 0; i < n; i++) {
            students[i] = new Client();
            students[i].start();
        }
 
    }
}