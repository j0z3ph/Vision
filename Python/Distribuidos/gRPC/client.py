import asyncio
import grpc
import calculadora_pb2
import calculadora_pb2_grpc

async def ejecutar():
    # Abrir canal de comunicación asíncrono
    async with grpc.aio.insecure_channel('localhost:50051') as canal:
        stub = calculadora_pb2_grpc.CalculadoraStub(canal)
        
        # Llamada remota para division
        peticion = calculadora_pb2.PeticionDivision(dividendo=100, divisor=4)
        respuesta = await stub.Dividir(peticion)
        print(f"Resultado de la division recibido: {respuesta.resultado}") 
        
        # Llamada remota para suma
        peticion = calculadora_pb2.PeticionSuma(operacion="5 + 6")
        respuesta = await stub.Sumar(peticion)
        print(f"Resultado de la suma recibido: {respuesta.resultado}") 
                

if __name__ == '__main__':
    asyncio.run(ejecutar())
