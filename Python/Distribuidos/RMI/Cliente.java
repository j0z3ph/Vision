import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;

public class Cliente {
    public static void main(String[] args) {
        try {
            Registry registry = LocateRegistry.getRegistry("localhost", 1099);
            Calculadora calc = (Calculadora) registry.lookup("CalculadoraService");
            
            int resultado = calc.sumar(6, 7);
            System.out.println("Resultado remoto: " + resultado);
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}
