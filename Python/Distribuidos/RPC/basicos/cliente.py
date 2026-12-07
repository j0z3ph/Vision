import xmlrpc.client

proxy = xmlrpc.client.ServerProxy("http://localhost:8000/")

resultado = proxy.sumar(15, 25)
print(f"Resultado recibido del servidor: {resultado}")
