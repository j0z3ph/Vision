from xmlrpc.server import SimpleXMLRPCServer

def sumar(a, b):
    print(f"Calculando {a} + {b}...")
    return a + b

servidor = SimpleXMLRPCServer(("localhost", 8000))
print("Servidor RPC escuchando en el puerto 8000...")

servidor.register_function(sumar, "sumar")

servidor.serve_forever()
