import asyncio
import grpc
import calculadora_pb2
import calculadora_pb2_grpc

# Implementar el servicio definido en el .proto
class CalculadoraServicer(calculadora_pb2_grpc.CalculadoraServicer):
    async def Dividir(self, request, context):
        print(f"Dividiendo {request.dividendo} / {request.divisor}...")
        
        if request.divisor == 0:
            # Manejo de errores en gRPC
            await context.abort(grpc.StatusCode.INVALID_ARGUMENT, "No se puede dividir entre cero")
            
        resultado = request.dividendo / request.divisor
        return calculadora_pb2.RespuestaDivision(resultado=resultado)
    
    async def Sumar(self, request, context):
        print(f"Sumando {request.operacion}...")

        resultado = eval(request.operacion)
        return calculadora_pb2.RespuestaSuma(resultado=resultado)

async def iniciar_servidor():
    servidor = grpc.aio.server()
    calculadora_pb2_grpc.add_CalculadoraServicer_to_server(CalculadoraServicer(), servidor)
    servidor.add_insecure_port('[::]:50051')
    print("Servidor gRPC escuchando en el puerto 50051...")
    await servidor.start()
    await servidor.wait_for_termination()

if __name__ == '__main__':
    asyncio.run(iniciar_servidor())
